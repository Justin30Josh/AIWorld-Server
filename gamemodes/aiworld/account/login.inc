
ShowLogin(playerid)
{
    AccountState[playerid] = ACCOUNT_LOGIN;

    new message[256];

    format(
        message,
        sizeof(message),
        "Welcome back, %s!\n\nEnter your password to access your account.",
        AccountName[playerid]
    );

    ShowPlayerDialog(
        playerid,
        DIALOG_LOGIN,
        DIALOG_STYLE_PASSWORD,
        "AIWorld - Login",
        message,
        "Login",
        "Exit"
    );
}

LoginAccount(playerid, const password[])
{
    if (AccountState[playerid] != ACCOUNT_LOGIN) return 0;
    if (!CanSubmitAuth(playerid)) return 1;

    if (strlen(password) < 8 || strlen(password) > 64)
    {
        SendClientMessage(playerid, -1, "Invalid password.");

        ShowLogin(playerid);
        return 1;
    }

    if (strlen(AccountPasswordHash[playerid]) != 60)
    {
        ShowAccountError(playerid);
        return 1;
    }

    if (!ReserveAuthAttempt(playerid, false)) return 1;

    AccountState[playerid] = ACCOUNT_PROCESSING;
    PendingAuthJobs++;

    if (!bcrypt_verify(
        playerid,
        "OnAccountPasswordVerified",
        password,
        AccountPasswordHash[playerid],
        "i",
        AccountSession[playerid]
    ))
    {
        FinishAuthJob();
        ShowAccountError(playerid);
    }

    return 1;
}

forward OnAccountPasswordVerified(playerid, bool:success, session);

public OnAccountPasswordVerified(playerid, bool:success, session)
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

    if (!success)
    {
        LoginAttempts[playerid]++;

        if (LoginAttempts[playerid] >= 3)
        {
            ShowAuthNotice(playerid, "AIWorld - Login", "Too many incorrect passwords. Please reconnect later.");
            return 1;
        }

        SendClientMessage(
            playerid,
            -1,
            "Incorrect password. Please try again."
        );

        ShowLogin(playerid);
        return 1;
    }

    CompleteAuthentication(playerid);

    return 1;
}
