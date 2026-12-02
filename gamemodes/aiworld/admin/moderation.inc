// Use stable account IDs for sanctions, never a reusable connection/player ID.
#define ADMIN_REASON_LENGTH 100
#define ADMIN_ACTION_WARN 1
#define ADMIN_ACTION_KICK 2
#define ADMIN_ACTION_BAN 3
#define ADMIN_ACTION_UNBAN 4

// Avoid color codes, TextDraw formatting tokens, control characters and blank reasons.
bool:ValidAdminReason(const reason[])
{
    new length = strlen(reason), bool:hasText = false;
    if (length < 3 || length > ADMIN_REASON_LENGTH) return false;
    for (new i = 0; i < length; i++)
    {
        if (reason[i] < 32 || reason[i] > 126 || reason[i] == '{' || reason[i] == '}' || reason[i] == '~') return false;
        if (reason[i] != ' ') hasText = true;
    }
    return hasText;
}

bool:ParseAdminTarget(const args[], &accountid, reason[], size)
{
    new i = 0, digit;
    accountid = 0;
    while (args[i] == ' ') i++;
    while (args[i] >= '0' && args[i] <= '9')
    {
        digit = args[i++] - '0';
        if (accountid > (2147483647 - digit) / 10) return false;
        accountid = accountid * 10 + digit;
    }
    if (accountid <= 0 || args[i] != ' ') return false;
    while (args[i] == ' ') i++;
    if (strlen(args) - i >= size) return false;
    strmid(reason, args, i, strlen(args), size);
    return ValidAdminReason(reason);
}

FindOnlineAccount(accountid)
{
    for (new i = 0; i < MAX_PLAYERS; i++)
        if (IsPlayerConnected(i) && AccountState[i] == ACCOUNT_AUTHENTICATED && AccountID[i] == accountid) return i;
    return INVALID_PLAYER_ID;
}

// The active ban change and audit record commit together or roll back together.
bool:ChangeAccountBan(actor, target, const reason[], bool:ban)
{
    if (!AdminExecuteSQL("START TRANSACTION")) return false;
    new query[512];
    if (ban)
        mysql_format(Database, query, sizeof(query), "INSERT INTO account_bans (account_id, banned_by, reason) VALUES (%d, %d, '%e')", target, actor, reason);
    else mysql_format(Database, query, sizeof(query), "DELETE FROM account_bans WHERE account_id = %d", target);

    if (!AdminExecuteSQL(query, 1) || !WriteAdminAction(actor, target, ban ? "ban" : "unban", reason))
    {
        AdminExecuteSQL("ROLLBACK");
        return false;
    }
    if (!AdminExecuteSQL("COMMIT"))
    {
        AdminExecuteSQL("ROLLBACK");
        return false;
    }
    return true;
}

ModerateAccount(playerid, action, const args[])
{
    new minimum = action >= ADMIN_ACTION_BAN ? ADMIN_ADMINISTRATOR : ADMIN_MODERATOR;
    if (!RequireAdmin(playerid, minimum)) return 1;
    new target, reason[ADMIN_REASON_LENGTH + 1];
    if (!ParseAdminTarget(args, target, reason, sizeof(reason)))
    {
        SendClientMessage(playerid, -1, "Usage: /warn, /kick, /ban or /unban <account ID> <reason (3-100 characters)>.");
        SendClientMessage(playerid, -1, "Use /players for online account IDs. Offline IDs are available in the database.");
        return 1;
    }
    new targetLevel, banID;
    if (!ReadAdminAccess(target, targetLevel, banID))
    {
        SendClientMessage(playerid, -1, "Account not found or database unavailable.");
        return 1;
    }
    if (target == AccountID[playerid] || targetLevel >= AdminLevel[playerid])
    {
        SendClientMessage(playerid, -1, "You cannot moderate yourself or staff of equal/higher rank.");
        return 1;
    }
    new online = FindOnlineAccount(target);
    new message[144];
    if (action == ADMIN_ACTION_WARN || action == ADMIN_ACTION_KICK)
    {
        if (online == INVALID_PLAYER_ID)
        {
            SendClientMessage(playerid, -1, "That account must be online for warnings or kicks.");
            return 1;
        }
        if (!WriteAdminAction(AccountID[playerid], target, action == ADMIN_ACTION_WARN ? "warn" : "kick", reason))
        {
            SendClientMessage(playerid, -1, "Could not record the action. No moderation was applied.");
            return 1;
        }
        if (action == ADMIN_ACTION_KICK) Kick(online);
        else
        {
            format(message, sizeof(message), "Staff warning: %s", reason);
            SendClientMessage(online, ADMIN_COLOUR, message);
        }
    }
    else
    {
        new bool:ban = action == ADMIN_ACTION_BAN;
        if ((ban && banID != 0) || (!ban && banID == 0))
        {
            SendClientMessage(playerid, -1, ban ? "That account is already banned." : "That account is not banned.");
            return 1;
        }
        if (!ChangeAccountBan(AccountID[playerid], target, reason, ban))
        {
            SendClientMessage(playerid, -1, "Ban operation failed. Check the database and logs before retrying.");
            return 1;
        }
        if (ban && online != INVALID_PLAYER_ID)
        {
            Kick(online);
        }
    }
    format(message, sizeof(message), "Moderation action recorded for account #%d.", target);
    SendClientMessage(playerid, ADMIN_COLOUR, message);
    return 1;
}

// Reports are kept in the audit table, with persistent account and global rate limits.
SubmitStaffReport(playerid, const reason[])
{
    if (!AdminIsPlaying(playerid) || !AdminSchemaReady) return 1;
    if (!ValidAdminReason(reason))
    {
        SendClientMessage(playerid, -1, "Usage: /report <message (3-100 plain ASCII characters)>.");
        return 1;
    }
    new now = gettime();
    if (now - LastReportRequest[playerid] < 5)
    {
        SendClientMessage(playerid, -1, "Wait a few seconds before trying again.");
        return 1;
    }
    LastReportRequest[playerid] = now;
    new query[384];
    mysql_format(Database, query, sizeof(query), "SELECT COUNT(*) AS total, COALESCE(SUM(actor_account_id = %d), 0) AS own FROM admin_actions WHERE action = 'report' AND created_at >= NOW() - INTERVAL 60 SECOND", AccountID[playerid]);
    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        SendClientMessage(playerid, -1, "Report service is unavailable. Try again later.");
        return 1;
    }
    new total, own;
    cache_get_value_name_int(0, "total", total);
    cache_get_value_name_int(0, "own", own);
    cache_delete(result);
    if (own >= 1 || total >= 20)
    {
        SendClientMessage(playerid, -1, "Report limit reached. Please wait a minute.");
        return 1;
    }
    if (!WriteAdminAction(AccountID[playerid], 0, "report", reason))
    {
        SendClientMessage(playerid, -1, "Could not save your report. Try again later.");
        return 1;
    }
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (AdminIsPlaying(i) && AdminDuty[i] && AdminLevel[i] >= ADMIN_HELPER)
            SendClientMessage(i, ADMIN_COLOUR, "New player report. Use /reports to review it.");
    }
    SendClientMessage(playerid, ADMIN_COLOUR, "Report saved. Staff can review it even if nobody is on duty.");
    return 1;
}
