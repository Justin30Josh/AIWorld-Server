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

ShowRegistration(playerid)
{
    AccountState[playerid] = ACCOUNT_REGISTER;

    new message[256];

    format(
        message,
        sizeof(message),
        "Welcome to AIWorld, %s!\n\nCreate a password to register your account.\nPassword must contain 8 to 64 characters.",
        AccountName[playerid]
    );

    ShowPlayerDialog(
        playerid,
        DIALOG_REGISTER,
        DIALOG_STYLE_PASSWORD,
        "AIWorld - Registration",
        message,
        "Register",
        "Exit"
    );
}

RegisterAccount(playerid, const password[])
{
    if (AccountState[playerid] != ACCOUNT_REGISTER) return 0;
    if (!CanSubmitAuth(playerid)) return 1;

    if (strlen(password) < 8 || strlen(password) > 64)
    {
        SendClientMessage(
            playerid,
            -1,
            "Password must contain 8 to 64 characters."
        );

        ShowRegistration(playerid);
        return 1;
    }

    if (!ReserveAuthAttempt(playerid, true)) return 1;

    AccountState[playerid] = ACCOUNT_PROCESSING;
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
