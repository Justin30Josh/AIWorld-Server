
ShowLoginMessage(playerid, const feedback[])
{
    AccountState[playerid] = ACCOUNT_LOGIN;
    ShowMenuBackdrop(playerid, "Sign in", "Your journey starts here");
    new message[384];
    format(message, sizeof(message), "{E8BF6A}Account: %s{FFFFFF}\n\nEnter your password to continue.", AccountName[playerid]);
    if (feedback[0] != EOS)
    {
        strcat(message, "\n\n{F5A5A5}", sizeof(message));
        strcat(message, feedback, sizeof(message));
    }
    ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
        "AIWorld | Sign in", message, "Login", "Exit");
}

ShowLogin(playerid)
{
    ShowLoginMessage(playerid, "");
}

LoginAccount(playerid, const password[])
{
    if (AccountState[playerid] != ACCOUNT_LOGIN) return 0;
    if (!CanSubmitAuth(playerid)) return 1;

    if (strlen(password) < 8 || strlen(password) > 64)
    {
        ShowLoginMessage(playerid, "Enter a password of 8 to 64 characters.");
        return 1;
    }

    if (strlen(AccountPasswordHash[playerid]) != 60)
    {
        ShowAccountError(playerid);
        return 1;
    }

    if (!ReserveAuthAttempt(playerid, false)) return 1;

    AccountState[playerid] = ACCOUNT_PROCESSING;
    ShowMenuBackdrop(playerid, "Please wait", "Securing your account...");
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

        ShowLoginMessage(playerid, "Incorrect password. Please try again.");
        return 1;
    }

    CompleteAuthentication(playerid);

    return 1;
}
