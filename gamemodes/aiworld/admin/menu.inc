#define DIALOG_ADMIN_MENU 1200
#define DIALOG_ADMIN_INFO 1201
#define ADMIN_LIST_PAGE_SIZE 12

ShowStaffHelp(playerid)
{
    if (!RequireAdmin(playerid, ADMIN_HELPER, false)) return 1;
    new body[1024];
    strcat(body, "{E8BF6A}Staff commands{FFFFFF}\n/admin - Staff menu\n/aduty - Toggle duty\n/admins - Available staff\n/players [page] - Online account IDs\n/reports - Recent player reports\n", sizeof(body));
    if (AdminLevel[playerid] >= ADMIN_MODERATOR)
        strcat(body, "\n/warn <account ID> <reason>\n/kick <account ID> <reason>\n", sizeof(body));
    if (AdminLevel[playerid] >= ADMIN_ADMINISTRATOR)
        strcat(body, "\n/ban <account ID> <reason>\n/unban <account ID> <reason>\n/adminlogs - Recent moderation records\n", sizeof(body));
    strcat(body, "\nStaff actions require duty. Account IDs are not player IDs.\nUse /admin again to return to the menu.", sizeof(body));
    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_MSGBOX, "AIWorld | Staff help", body, "Close", "");
    return 1;
}

ShowAdminMenu(playerid)
{
    if (!RequireAdmin(playerid, ADMIN_HELPER, false)) return 1;
    if (SwitchConfirmation[playerid]) return 1;
    new rank[32], title[80], body[256];
    GetAdminRankName(AdminLevel[playerid], rank, sizeof(rank));
    format(title, sizeof(title), "AIWorld | %s - %s duty", rank, AdminDuty[playerid] ? "On" : "Off");
    format(body, sizeof(body), "{E8BF6A}%s staff duty{FFFFFF}\nOnline players\nRecent player reports\nStaff commands", AdminDuty[playerid] ? "Leave" : "Begin");
    if (AdminLevel[playerid] >= ADMIN_ADMINISTRATOR) strcat(body, "\nRecent moderation records", sizeof(body));
    AdminMenuOpen[playerid] = true;
    ShowPlayerDialog(playerid, DIALOG_ADMIN_MENU, DIALOG_STYLE_LIST, title, body, "Select", "Close");
    return 1;
}

ShowOnlineAccounts(playerid, page)
{
    if (!RequireAdmin(playerid, ADMIN_HELPER)) return 1;
    if (page < 1 || page > MAX_PLAYERS) page = 1;
    new body[1800], line[128], title[96], rank[32], shown, total;
    strcat(body, "{E8BF6A}Account ID | Player ID | Character | Rank{FFFFFF}\n", sizeof(body));
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!IsPlayerConnected(i) || AccountState[i] != ACCOUNT_AUTHENTICATED) continue;
        total++;
        if (total <= (page - 1) * ADMIN_LIST_PAGE_SIZE || shown >= ADMIN_LIST_PAGE_SIZE) continue;
        GetAdminRankName(AdminLevel[i], rank, sizeof(rank));
        format(line, sizeof(line), "#%d | %d | %s | %s\n", AccountID[i], i, CharacterReady[i] ? CharacterName[i] : "In menu", rank);
        strcat(body, line, sizeof(body));
        shown++;
    }
    if (shown == 0) strcat(body, "No accounts on this page.\n", sizeof(body));
    strcat(body, "\nUse /players <page> to see more.\nModeration commands use account ID (#), not player ID.", sizeof(body));
    format(title, sizeof(title), "AIWorld | Online accounts - page %d / %d", page, total > 0 ? (total + ADMIN_LIST_PAGE_SIZE - 1) / ADMIN_LIST_PAGE_SIZE : 1);
    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_MSGBOX, title, body, "Close", "");
    return 1;
}

ShowAvailableStaff(playerid)
{
    if (!AdminIsPlaying(playerid)) return 1;
    new body[1400], line[96], rank[32], shown, total;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (!AdminIsPlaying(i) || !AdminDuty[i] || AdminLevel[i] < ADMIN_HELPER) continue;
        total++;
        if (shown >= 12) continue;
        GetAdminRankName(AdminLevel[i], rank, sizeof(rank));
        format(line, sizeof(line), "%s - %s\n", CharacterName[i], rank);
        strcat(body, line, sizeof(body));
        shown++;
    }
    if (shown == 0) strcat(body, "No staff are on duty right now.\n", sizeof(body));
    if (total > shown)
    {
        format(line, sizeof(line), "And %d more staff on duty.\n", total - shown);
        strcat(body, line, sizeof(body));
    }
    strcat(body, "\nUse /report <message> to request assistance.", sizeof(body));
    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_MSGBOX, "AIWorld | Available staff", body, "Close", "");
    return 1;
}

ShowAdminRecords(playerid, bool:reports)
{
    if (!RequireAdmin(playerid, reports ? ADMIN_HELPER : ADMIN_ADMINISTRATOR)) return 1;
    new query[256];
    format(query, sizeof(query), "SELECT actor_account_id, COALESCE(target_account_id, 0) AS target_id, action, reason, created_at FROM admin_actions WHERE action %s 'report' ORDER BY id DESC LIMIT 10", reports ? "=" : "<>");
    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        SendClientMessage(playerid, -1, "Could not load records. Try again later.");
        return 1;
    }
    new body[2400], line[220], action[25], reason[101], stamp[20], actor, target;
    for (new i = 0; i < cache_num_rows(); i++)
    {
        cache_get_value_name_int(i, "actor_account_id", actor);
        cache_get_value_name_int(i, "target_id", target);
        cache_get_value_name(i, "action", action, sizeof(action));
        cache_get_value_name(i, "reason", reason, sizeof(reason));
        cache_get_value_name(i, "created_at", stamp, sizeof(stamp));
        if (target > 0) format(line, sizeof(line), "%s | #%d -> #%d | %s\n%s\n\n", stamp, actor, target, action, reason);
        else format(line, sizeof(line), "%s | #%d | %s\n%s\n\n", stamp, actor, action, reason);
        strcat(body, line, sizeof(body));
    }
    cache_delete(result);
    if (body[0] == EOS) strcat(body, "No records yet.", sizeof(body));
    ShowPlayerDialog(playerid, DIALOG_ADMIN_INFO, DIALOG_STYLE_MSGBOX, reports ? "AIWorld | Recent reports" : "AIWorld | Recent moderation", body, "Close", "");
    return 1;
}

HandleAdminDialog(playerid, dialogid, response, listitem)
{
    if (dialogid == DIALOG_ADMIN_INFO) return 1;
    if (dialogid != DIALOG_ADMIN_MENU) return 0;
    if (!AdminMenuOpen[playerid]) return 1;
    AdminMenuOpen[playerid] = false;
    if (!response || !AdminIsPlaying(playerid) || SwitchConfirmation[playerid]) return 1;
    // One response per opened menu; every operation rechecks permission.
    switch (listitem)
    {
        case 0: ToggleAdminDuty(playerid);
        case 1: ShowOnlineAccounts(playerid, 1);
        case 2: ShowAdminRecords(playerid, true);
        case 3: ShowStaffHelp(playerid);
        case 4: ShowAdminRecords(playerid, false);
    }
    return 1;
}

// Small dependency-free parser; all command paths require live character state.
HandleAdminCommand(playerid, const cmdtext[])
{
    new split = 0, command[20], args[128];
    while (cmdtext[split] != EOS && cmdtext[split] != ' ') split++;
    if (split >= sizeof(command)) return 0;
    strmid(command, cmdtext, 0, split, sizeof(command));
    new action = 0;
    if (!strcmp(command, "/warn", true)) action = ADMIN_ACTION_WARN;
    else if (!strcmp(command, "/kick", true)) action = ADMIN_ACTION_KICK;
    else if (!strcmp(command, "/ban", true)) action = ADMIN_ACTION_BAN;
    else if (!strcmp(command, "/unban", true)) action = ADMIN_ACTION_UNBAN;
    if (action == 0 && strcmp(command, "/admin", true) && strcmp(command, "/aduty", true) &&
        strcmp(command, "/admins", true) && strcmp(command, "/players", true) &&
        strcmp(command, "/adminlogs", true) && strcmp(command, "/reports", true) && strcmp(command, "/report", true)) return 0;
    if (!AdminIsPlaying(playerid)) return 1;
    if (SwitchConfirmation[playerid]) return 1;
    new now = gettime();
    if (now - LastAdminCommand[playerid] < 1) return 1;
    LastAdminCommand[playerid] = now;
    AdminMenuOpen[playerid] = false;
    while (cmdtext[split] == ' ') split++;
    if (strlen(cmdtext) - split >= sizeof(args))
    {
        SendClientMessage(playerid, -1, "Command is too long.");
        return 1;
    }
    strmid(args, cmdtext, split, strlen(cmdtext), sizeof(args));
    if (action != 0) return ModerateAccount(playerid, action, args);
    if (!strcmp(command, "/admin", true)) return ShowAdminMenu(playerid);
    if (!strcmp(command, "/aduty", true)) { ToggleAdminDuty(playerid); return 1; }
    if (!strcmp(command, "/admins", true)) return ShowAvailableStaff(playerid);
    if (!strcmp(command, "/players", true))
    {
        new page = 1;
        if (args[0] != EOS)
        {
            if (strlen(args) > 4) return 1;
            for (new i = 0; args[i] != EOS; i++)
                if (args[i] < '0' || args[i] > '9') return 1;
            page = strval(args);
        }
        return ShowOnlineAccounts(playerid, page);
    }
    if (!strcmp(command, "/adminlogs", true)) return ShowAdminRecords(playerid, false);
    if (!strcmp(command, "/reports", true)) return ShowAdminRecords(playerid, true);
    return SubmitStaffReport(playerid, args);
}
