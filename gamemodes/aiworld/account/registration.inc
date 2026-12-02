bool:CanRegisterUsername(playerid)
{
    new query[192];
    mysql_format(Database, query, sizeof(query), "SELECT id FROM characters WHERE character_name = '%e' LIMIT 1", AccountName[playerid]);
    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return false;
    }
    new rows = cache_num_rows();
    cache_delete(result);
    if (rows > 0)
    {
        ShowAuthNotice(playerid, "AIWorld - Username unavailable", "This nickname is reserved by a character.\nReconnect with a different account nickname.");
        return false;
    }
    return true;
}

ShowRegistrationMessage(playerid, const feedback[])
{
    AccountState[playerid] = ACCOUNT_REGISTER;
    ShowMenuBackdrop(playerid, "Create account", "Your journey starts here");
    new message[384];
    format(message, sizeof(message), "{E8BF6A}Account: %s{FFFFFF}\n\nChoose a password (8 to 64 characters).\nYour roleplay name is chosen after registration.", AccountName[playerid]);
    if (feedback[0] != EOS)
    {
        strcat(message, "\n\n{F5A5A5}", sizeof(message));
        strcat(message, feedback, sizeof(message));
    }
    ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD,
        "AIWorld | Create account", message, "Register", "Exit");
}

ShowRegistration(playerid)
{
    ShowRegistrationMessage(playerid, "");
}

RegisterAccount(playerid, const password[])
{
    if (AccountState[playerid] != ACCOUNT_REGISTER) return 0;
    if (!CanSubmitAuth(playerid)) return 1;

    if (strlen(password) < 8 || strlen(password) > 64)
    {
        ShowRegistrationMessage(playerid, "Password must contain 8 to 64 characters.");
        return 1;
    }

    if (!ReserveAuthAttempt(playerid, true)) return 1;

    AccountState[playerid] = ACCOUNT_PROCESSING;
    ShowMenuBackdrop(playerid, "Please wait", "Securing your account...");
    PendingAuthJobs++;

    if (!bcrypt_hash(
        playerid,
        "OnAccountPasswordHashed",
        password,
        BCRYPT_COST,
        "i",
        AccountSession[playerid]
    ))
    {
        FinishAuthJob();
        ShowAccountError(playerid);
    }

    return 1;
}

forward OnAccountPasswordHashed(playerid, session);

public OnAccountPasswordHashed(playerid, session)
{
    FinishAuthJob();
    if (!IsPlayerConnected(playerid))
    {
        return 1;
    }

    if (AccountSession[playerid] != session ||
        AccountState[playerid] != ACCOUNT_PROCESSING)
    {
        return 1;
    }

    new passwordHash[BCRYPT_HASH_LENGTH];

    if (!bcrypt_get_hash(passwordHash))
    {
        ShowAccountError(playerid);
        return 1;
    }

    if (!CanRegisterUsername(playerid)) return 1;

    new query[512];

    mysql_format(
        Database,
        query,
        sizeof(query),
        "INSERT INTO accounts (username, password_hash) VALUES ('%e', '%e')",
        AccountName[playerid],
        passwordHash
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 1;
    }

    AccountID[playerid] = cache_insert_id();

    cache_delete(result);

    if (AccountID[playerid] <= 0)
    {
        ShowAccountError(playerid);
        return 1;
    }

    SendClientMessage(
        playerid,
        -1,
        "Your account has been registered successfully!"
    );

    CompleteAuthentication(playerid);

    return 1;
}
