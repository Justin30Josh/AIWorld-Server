// Account-level permissions. Duty is a session flag, never a character attribute.
#define ADMIN_HELPER 1
#define ADMIN_MODERATOR 2
#define ADMIN_ADMINISTRATOR 3
#define ADMIN_HEAD 4
#define ADMIN_OWNER 5
#define ADMIN_COLOUR 0xE8BF6AFF

new bool:AdminSchemaReady;

// Synchronous SQL follows the current local development architecture.
// Only use for trusted, bounded operations, not a per-frame callback.
bool:AdminExecuteSQL(const query[], expectedRows = -1)
{
    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE) return false;
    new bool:ok = true;
    if (expectedRows >= 0 && cache_affected_rows() != expectedRows) ok = false;
    cache_delete(result);
    return ok;
}

bool:CheckAdminSchema()
{
    AdminSchemaReady = false;
    if (!AdminExecuteSQL("SELECT account_id, banned_by, reason, banned_at FROM account_bans LIMIT 0")) return false;
    AdminSchemaReady = AdminExecuteSQL("SELECT id, actor_account_id, target_account_id, action, reason, created_at FROM admin_actions LIMIT 0");
    return AdminSchemaReady;
}

bool:ReadAdminAccess(accountid, &level, &banID)
{
    level = 0;
    banID = 0;
    if (accountid <= 0) return false;
    new query[256];
    mysql_format(Database, query, sizeof(query),
        "SELECT a.admin_level, COALESCE(b.account_id, 0) AS ban_id FROM accounts a LEFT JOIN account_bans b ON b.account_id = a.id WHERE a.id = %d LIMIT 1", accountid);
    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE) return false;
    if (cache_num_rows() != 1)
    {
        cache_delete(result);
        return false;
    }
    new bool:ok = cache_get_value_name_int(0, "admin_level", level) != 0;
    if (!cache_get_value_name_int(0, "ban_id", banID)) ok = false;
    cache_delete(result);
    if (!ok) return false;
    if (level < ADMIN_HELPER || level > ADMIN_OWNER) level = 0;
    return true;
}

bool:LoadAdminAccess(playerid)
{
    new level, banID;
    if (!AdminSchemaReady || !ReadAdminAccess(AccountID[playerid], level, banID))
    {
        ShowAccountError(playerid);
        return false;
    }
    if (banID != 0)
    {
        ShowAuthNotice(playerid, "AIWorld | Account suspended", "This account is permanently banned.\nContact server staff to appeal.");
        return false;
    }
    AdminLevel[playerid] = level;
    AdminDuty[playerid] = false;
    return true;
}

bool:AdminIsPlaying(playerid)
{
    return IsPlayerConnected(playerid) && AccountState[playerid] == ACCOUNT_AUTHENTICATED &&
        CharacterReady[playerid] && CharacterSpawned[playerid] && AccountID[playerid] > 0;
}

// Every privileged operation refreshes the rank. No client-provided rank is trusted.
bool:RequireAdmin(playerid, minimum, bool:needDuty = true)
{
    if (!AdminIsPlaying(playerid) || !AdminSchemaReady) return false;
    // Ordinary players cannot force repeated permission queries. New staff reconnect.
    if (AdminLevel[playerid] < ADMIN_HELPER)
    {
        SendClientMessage(playerid, -1, "You do not have staff permissions.");
        return false;
    }
    new level, banID;
    if (!ReadAdminAccess(AccountID[playerid], level, banID))
    {
        AdminLevel[playerid] = 0;
        AdminDuty[playerid] = false;
        SendClientMessage(playerid, -1, "Unable to verify staff permissions.");
        return false;
    }
    if (banID != 0)
    {
        AdminDuty[playerid] = false;
        Kick(playerid);
        return false;
    }
    if (level != AdminLevel[playerid]) AdminDuty[playerid] = false;
    AdminLevel[playerid] = level;
    if (level < minimum)
    {
        SendClientMessage(playerid, -1, "You do not have permission for this action.");
        return false;
    }
    if (needDuty && !AdminDuty[playerid])
    {
        SendClientMessage(playerid, -1, "Go on staff duty using /aduty first.");
        return false;
    }
    return true;
}

GetAdminRankName(level, output[], size)
{
    switch (level)
    {
        case ADMIN_HELPER: format(output, size, "Helper");
        case ADMIN_MODERATOR: format(output, size, "Moderator");
        case ADMIN_ADMINISTRATOR: format(output, size, "Administrator");
        case ADMIN_HEAD: format(output, size, "Head Administrator");
        case ADMIN_OWNER: format(output, size, "Owner");
        default: format(output, size, "Player");
    }
}

// Audit records contain account IDs, not passwords or IP addresses.
bool:WriteAdminAction(actor, target, const action[], const reason[])
{
    new query[512];
    mysql_format(Database, query, sizeof(query),
        "INSERT INTO admin_actions (actor_account_id, target_account_id, action, reason) VALUES (%d, NULLIF(%d, 0), '%e', '%e')", actor, target, action, reason);
    return AdminExecuteSQL(query, 1);
}

ToggleAdminDuty(playerid)
{
    if (!RequireAdmin(playerid, ADMIN_HELPER, false)) return 0;
    new bool:nextDuty = !AdminDuty[playerid];
    if (!WriteAdminAction(AccountID[playerid], 0, nextDuty ? "duty_on" : "duty_off", "Manual staff duty toggle"))
    {
        SendClientMessage(playerid, -1, "Could not log duty change. Try again later.");
        return 0;
    }
    AdminDuty[playerid] = nextDuty;
    SendClientMessage(playerid, ADMIN_COLOUR, nextDuty ? "Staff duty ON. Use /admin for staff tools." : "Staff duty OFF. You are back in normal roleplay.");
    return 1;
}
