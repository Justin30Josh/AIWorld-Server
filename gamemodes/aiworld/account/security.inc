// Limits are intentionally configurable for shared networks and local testing.
#define REGISTRATION_LIMIT 2
#define REGISTRATION_SERVER_LIMIT 20
#define LOGIN_ACCOUNT_LIMIT 5
#define LOGIN_IP_LIMIT 15
#define LOGIN_SERVER_LIMIT 60
#define AUTH_MAX_PENDING 4
#define AUTH_TIMEOUT_SECONDS 120
#define LOOKUP_SERVER_LIMIT 60
#define LOOKUP_IP_LIMIT 12

new PendingAuthJobs;
new LastAuthSubmission[MAX_PLAYERS];
new AuthStartedAt[MAX_PLAYERS];
new LookupWindow;
new LookupTotal;
new LookupIPCount;
new LookupIP[LOOKUP_SERVER_LIMIT][46];
new LookupIPAttempts[LOOKUP_SERVER_LIMIT];

// Bound connection-triggered SQL lookups before doing any database work.
// Fixed one-minute window; RAM usage stays bounded even under reconnect floods.
bool:ReserveAccountLookup(playerid)
{
    new window = gettime() / 60;
    if (window != LookupWindow)
    {
        LookupWindow = window;
        LookupTotal = 0;
        LookupIPCount = 0;
    }
    if (LookupTotal >= LOOKUP_SERVER_LIMIT) return false;
    new ip[46];
    GetPlayerIp(playerid, ip, sizeof(ip));
    if (ip[0] == EOS) return false;

    for (new i = 0; i < LookupIPCount; i++)
    {
        if (strcmp(ip, LookupIP[i], false) != 0) continue;
        if (LookupIPAttempts[i] >= LOOKUP_IP_LIMIT) return false;
        LookupIPAttempts[i]++;
        LookupTotal++;
        return true;
    }

    if (LookupIPCount >= LOOKUP_SERVER_LIMIT) return false;
    format(LookupIP[LookupIPCount], 46, "%s", ip);
    LookupIPAttempts[LookupIPCount] = 1;
    LookupIPCount++;
    LookupTotal++;
    return true;
}

bool:CanSubmitAuth(playerid)
{
    new now = gettime();
    if (now - LastAuthSubmission[playerid] < 1)
    {
        if (AccountState[playerid] == ACCOUNT_REGISTER) ShowRegistrationMessage(playerid, "Please wait a moment before trying again.");
        else ShowLoginMessage(playerid, "Please wait a moment before trying again.");
        return false;
    }
    LastAuthSubmission[playerid] = now;
    if (PendingAuthJobs >= AUTH_MAX_PENDING)
    {
        if (AccountState[playerid] == ACCOUNT_REGISTER) ShowRegistrationMessage(playerid, "Authentication is busy. Try again shortly.");
        else ShowLoginMessage(playerid, "Authentication is busy. Try again shortly.");
        return false;
    }
    return true;
}

// Count all valid submissions, before bcrypt starts. These survive reconnects.
// Synchronous checks are serialized in this single game server process.
bool:ReserveAuthAttempt(playerid, bool:registration)
{
    new ip[46], query[768], byIP, byAccount, globalTotal;
    GetPlayerIp(playerid, ip, sizeof(ip));
    if (ip[0] == EOS)
    {
        ShowAccountError(playerid);
        return false;
    }

    if (registration)
    {
        mysql_format(Database, query, sizeof(query),
            "SELECT (SELECT COUNT(*) FROM account_registration_attempts WHERE ip_address = '%e' AND attempted_at > NOW() - INTERVAL 24 HOUR) AS ip_total, (SELECT COUNT(*) FROM account_registration_attempts WHERE attempted_at > NOW() - INTERVAL 1 HOUR) AS global_total", ip);
    }
    else
    {
        mysql_format(Database, query, sizeof(query),
            "SELECT (SELECT COUNT(*) FROM account_login_attempts WHERE ip_address = '%e' AND attempted_at > NOW() - INTERVAL 5 MINUTE) AS ip_total, (SELECT COUNT(*) FROM account_login_attempts WHERE account_id = %d AND attempted_at > NOW() - INTERVAL 5 MINUTE) AS account_total, (SELECT COUNT(*) FROM account_login_attempts WHERE attempted_at > NOW() - INTERVAL 1 MINUTE) AS global_total", ip, AccountID[playerid]);
    }

    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return false;
    }
    cache_get_value_name_int(0, "ip_total", byIP);
    cache_get_value_name_int(0, "global_total", globalTotal);
    if (!registration) cache_get_value_name_int(0, "account_total", byAccount);
    cache_delete(result);

    if (registration && (byIP >= REGISTRATION_LIMIT || globalTotal >= REGISTRATION_SERVER_LIMIT))
    {
        ShowAuthNotice(playerid, "Registration limit", "Too many recent registrations from this network or server.\nPlease try again later. Existing accounts can still log in.");
        return false;
    }
    if (!registration && (byIP >= LOGIN_IP_LIMIT || byAccount >= LOGIN_ACCOUNT_LIMIT || globalTotal >= LOGIN_SERVER_LIMIT))
    {
        ShowAuthNotice(playerid, "Login limit", "Too many recent login attempts.\nPlease reconnect and try again in a few minutes.");
        return false;
    }

    if (registration)
        mysql_format(Database, query, sizeof(query), "INSERT INTO account_registration_attempts (ip_address) VALUES ('%e')", ip);
    else
        mysql_format(Database, query, sizeof(query), "INSERT INTO account_login_attempts (account_id, ip_address) VALUES (%d, '%e')", AccountID[playerid], ip);

    result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return false;
    }
    cache_delete(result);
    return true;
}

// Bound the number of queued jobs even if the client disconnects mid-hash.
// Release a reservation in the callback BEFORE checking the connection token.
FinishAuthJob()
{
    if (PendingAuthJobs > 0) PendingAuthJobs--;
}

forward CleanupAuthAttempts();
public CleanupAuthAttempts()
{
    new Cache:result = mysql_query(Database,
        "DELETE FROM account_registration_attempts WHERE attempted_at <= NOW() - INTERVAL 24 HOUR");
    if (result == MYSQL_INVALID_CACHE) print("[DATABASE] Registration throttle unavailable. Run database/upgrade_existing.sql.");
    else cache_delete(result);

    result = mysql_query(Database,
        "DELETE FROM account_login_attempts WHERE attempted_at <= NOW() - INTERVAL 5 MINUTE");
    if (result == MYSQL_INVALID_CACHE) print("[DATABASE] Login throttle unavailable. Run database/upgrade_existing.sql.");
    else cache_delete(result);
    return 1;
}

// One shared timer avoids creating a new timer for every reconnect.
forward CheckAuthDeadlines();
public CheckAuthDeadlines()
{
    new now = gettime();
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid) && AccountState[playerid] != ACCOUNT_AUTHENTICATED &&
            now - AuthStartedAt[playerid] >= AUTH_TIMEOUT_SECONDS)
        {
            Kick(playerid);
        }
    }
    return 1;
}

ShortenAuthDeadline(playerid)
{
    AuthStartedAt[playerid] = gettime() - AUTH_TIMEOUT_SECONDS + 10;
}
