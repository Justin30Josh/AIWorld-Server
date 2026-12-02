#define DIALOG_REGISTER 1000
#define DIALOG_LOGIN 1001
#define DIALOG_ACCOUNT_NOTICE 1002

enum E_ACCOUNT_STATE
{
    ACCOUNT_NONE,
    ACCOUNT_REGISTER,
    ACCOUNT_LOGIN,
    ACCOUNT_PROCESSING,
    ACCOUNT_AUTHENTICATED
};

new E_ACCOUNT_STATE:AccountState[MAX_PLAYERS];

new AccountID[MAX_PLAYERS];
new AccountName[MAX_PLAYERS][MAX_PLAYER_NAME + 1];
new AccountPasswordHash[MAX_PLAYERS][BCRYPT_HASH_LENGTH];
new AccountSession[MAX_PLAYERS];
new LoginAttempts[MAX_PLAYERS];
new AdminLevel[MAX_PLAYERS];
new bool:AdminDuty[MAX_PLAYERS];
new bool:AdminMenuOpen[MAX_PLAYERS];
new LastAdminCommand[MAX_PLAYERS];
new LastReportRequest[MAX_PLAYERS];

ResetAccount(playerid)
{
    AccountSession[playerid]++;

    AccountID[playerid] = 0;
    AccountName[playerid][0] = EOS;
    AccountPasswordHash[playerid][0] = EOS;
    AccountState[playerid] = ACCOUNT_NONE;
    LoginAttempts[playerid] = 0;
    AdminLevel[playerid] = 0;
    AdminDuty[playerid] = false;
    AdminMenuOpen[playerid] = false;
    LastAdminCommand[playerid] = 0;
    LastReportRequest[playerid] = 0;
}

ShowAuthNotice(playerid, const title[], const message[])
{
    AccountState[playerid] = ACCOUNT_NONE;
    AdminLevel[playerid] = 0;
    AdminDuty[playerid] = false;
    AccountPasswordHash[playerid][0] = EOS;
    ShowMenuBackdrop(playerid, "Account notice", "Please read the message below");
    ShortenAuthDeadline(playerid);
    ShowPlayerDialog(playerid, DIALOG_ACCOUNT_NOTICE, DIALOG_STYLE_MSGBOX,
        title, message, "Exit", "");
}

ShowAccountError(playerid)
{
    ShowAuthNotice(playerid, "AIWorld - Error", "An account error occurred. Please reconnect.");
}

CheckAccount(playerid)
{
    // Capture the launcher nickname ONCE. Never read the visible character name as an account name.
    GetPlayerName(playerid, AccountName[playerid], MAX_PLAYER_NAME + 1);
    if (strlen(AccountName[playerid]) < 3 || strlen(AccountName[playerid]) > 24 ||
        !IsValidNickName(AccountName[playerid]) || strfind(AccountName[playerid], "AIW_Login_", true) == 0)
    {
        ShowAuthNotice(playerid, "AIWorld - Username", "Choose a valid launcher nickname (3 to 24 characters).\nAIW_Login_ is reserved for the server.");
        return 1;
    }
    if (!ReserveAccountLookup(playerid))
    {
        ShowAuthNotice(playerid, "AIWorld - Connection limit", "Too many recent connections. Please try again in a minute.");
        return 1;
    }
    // Release the launcher nickname while authenticating or selecting characters.
    if (!ReleaseCharacterName(playerid))
    {
        ShowAccountError(playerid);
        return 1;
    }

    new query[256];
    mysql_format(
        Database,
        query,
        sizeof(query),
        "SELECT id, password_hash FROM accounts WHERE username = '%e' LIMIT 1",
        AccountName[playerid]
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 1;
    }

    if (cache_num_rows() == 0)
    {
        cache_delete(result);

        if (CanRegisterUsername(playerid)) ShowRegistration(playerid);
        return 1;
    }

    cache_get_value_name_int(
        0,
        "id",
        AccountID[playerid]
    );

    cache_get_value_name(
        0,
        "password_hash",
        AccountPasswordHash[playerid],
        BCRYPT_HASH_LENGTH
    );

    cache_delete(result);

    ShowLogin(playerid);

    return 1;
}

CompleteAuthentication(playerid)
{
    for (new otherid = 0; otherid < MAX_PLAYERS; otherid++)
    {
        if (otherid != playerid && IsPlayerConnected(otherid) &&
            AccountState[otherid] == ACCOUNT_AUTHENTICATED &&
            AccountID[otherid] == AccountID[playerid])
        {
            ShowAuthNotice(playerid, "AIWorld - Account in use", "This account is already connected. Disconnect the other session first.");
            return 1;
        }
    }

    // Enforce account bans and load staff rank only after password verification.
    if (!LoadAdminAccess(playerid)) return 1;

    new query[128];

    mysql_format(
        Database,
        query,
        sizeof(query),
        "UPDATE accounts SET last_login = NOW() WHERE id = %d",
        AccountID[playerid]
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 1;
    }

    cache_delete(result);

    AccountState[playerid] = ACCOUNT_AUTHENTICATED;
    AccountPasswordHash[playerid][0] = EOS;
    LoginAttempts[playerid] = 0;

    ShowCharacterSelection(playerid);

    return 1;
}
