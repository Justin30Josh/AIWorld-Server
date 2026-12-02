#include <open.mp>
#include <a_mysql>
#include <samp_bcrypt>

#include "aiworld/core/settings.inc"
#include "aiworld/database/connection.inc"
#include "aiworld/player/data.inc"

forward bool:ReserveAccountLookup(playerid);
forward bool:CanRegisterUsername(playerid);
forward bool:ReleaseCharacterName(playerid);
forward bool:LoadAdminAccess(playerid);

#include "aiworld/account/account.inc"
#include "aiworld/account/security.inc"
#include "aiworld/account/registration.inc"
#include "aiworld/account/login.inc"

#define DIALOG_CHARACTER_SELECT 1103
#define MAX_ACCOUNT_CHARACTERS 3

#include "aiworld/player/spawn.inc"
#include "aiworld/ui/theme.inc"
#include "aiworld/ui/components.inc"
#include "aiworld/ui/selector.inc"
#include "aiworld/character/character.inc"
#include "aiworld/character/selection.inc"
#include "aiworld/character/creation.inc"
#include "aiworld/character/switch.inc"
#include "aiworld/admin/permissions.inc"
#include "aiworld/admin/moderation.inc"
#include "aiworld/admin/menu.inc"

new CharacterSaveTimer;
new AuthCleanupTimer;
new AuthDeadlineTimer;

main()
{
    print("AIWorld Server Started!");
}

public OnGameModeInit()
{
    if (!ConnectDatabase())
    {
        SendRconCommand("exit");
        return 1;
    }

    if (!CheckAdminSchema())
    {
        print("[ADMIN] Missing administration tables. Run database/migrations/001_administration.sql.");
        SendRconCommand("exit");
        return 1;
    }

    bcrypt_set_thread_limit(2);
    CleanupAuthAttempts();
    AuthCleanupTimer = SetTimer("CleanupAuthAttempts", 300000, true);
    AuthDeadlineTimer = SetTimer("CheckAuthDeadlines", 5000, true);

    SetGameModeText("AIWorld Roleplay");
    SetupPlayerSpawn();
    EnableStuntBonusForAll(false);
    CharacterSaveTimer = SetTimer("AutoSaveCharacters", 60000, true);

    return 1;
}

public OnGameModeExit()
{
    if (CharacterSaveTimer != 0)
    {
        KillTimer(CharacterSaveTimer);
        AutoSaveCharacters();
    }
    if (AuthCleanupTimer != 0) KillTimer(AuthCleanupTimer);
    if (AuthDeadlineTimer != 0) KillTimer(AuthDeadlineTimer);
    DisconnectDatabase();
    return 1;
}

public OnPlayerConnect(playerid)
{
    ResetAccount(playerid);
    ResetCharacter(playerid);

    SelectorCount[playerid] = 0;
    SelectorInteractive[playerid] = false;
    SelectorCursorPending[playerid] = false;
    SelectorGeneration[playerid] = 0;
    SimpleSelector[playerid] = false;
    SimpleHubConfirm[playerid] = false;
    LastAuthSubmission[playerid] = 0;
    AuthStartedAt[playerid] = gettime();
    LastCharacterSwitch[playerid] = 0;
    LastCharacterCombat[playerid] = 0;
    LastPlayedCharacter[playerid] = 0;
    SwitchConfirmation[playerid] = false;
    PutInSelectionMode(playerid);

    CheckAccount(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    SaveCharacter(playerid);
    SelectorCount[playerid] = 0;
    SelectorInteractive[playerid] = false;
    SelectorCursorPending[playerid] = false;
    ResetCharacter(playerid);
    ResetAccount(playerid);
    return 1;
}

public OnPlayerRequestSpawn(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || !CharacterReady[playerid] || CharacterSpawned[playerid])
    {
        return 0;
    }

    PrepareCharacterSpawn(playerid);
    return 1;
}

public OnPlayerSpawn(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || !CharacterReady[playerid])
    {
        TogglePlayerSpectating(playerid, true);
        return 1;
    }

    if (CharacterSpawned[playerid]) return 1;
    ApplyCharacterSpawn(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    SwitchConfirmation[playerid] = false;
    AdminDuty[playerid] = false;
    AdminMenuOpen[playerid] = false;
    if (CharacterReady[playerid])
    {
        PrepareCharacterRespawn(playerid);
        SaveCharacter(playerid);
    }
    return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    switch (dialogid)
    {
        case DIALOG_REGISTER:
        {
            if (AccountState[playerid] != ACCOUNT_REGISTER)
            {
                return 1;
            }
            if (!response)
            {
                Kick(playerid);
                return 1;
            }
            RegisterAccount(playerid, inputtext);
            return 1;
        }
        case DIALOG_LOGIN:
        {
            if (AccountState[playerid] != ACCOUNT_LOGIN)
            {
                return 1;
            }
            if (!response)
            {
                Kick(playerid);
                return 1;
            }
            LoginAccount(playerid, inputtext);
            return 1;
        }
        case DIALOG_ACCOUNT_NOTICE:
        {
            if (AccountState[playerid] == ACCOUNT_NONE) Kick(playerid);
            return 1;
        }
    }

    if (HandleAdminDialog(playerid, dialogid, response, listitem)) return 1;
    if (HandleSimpleSelectorDialog(playerid, dialogid, response, listitem)) return 1;
    if (HandleCharacterSwitchDialog(playerid, dialogid, response)) return 1;
    return HandleCharacterDialog(playerid, dialogid, response, listitem, inputtext);
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (HandleAdminCommand(playerid, cmdtext)) return 1;
    if (!strcmp(cmdtext, "/simpleui", true))
    {
        if (AccountState[playerid] != ACCOUNT_AUTHENTICATED) return 1;
        if (CharacterReady[playerid] && CharacterSpawned[playerid])
        {
            SimpleSelector[playerid] = !SimpleSelector[playerid];
            SendClientMessage(playerid, -1, SimpleSelector[playerid] ? "Simple mode ON: menus use lists without previews." : "Visual mode ON: menus use character previews.");
            SendClientMessage(playerid, -1, "Use /characters to open the menu, or /simpleui to change mode again.");
        }
        else if (!SimpleSelector[playerid] && CharacterCreationStep[playerid] == DIALOG_CHARACTER_SELECT)
        {
            SimpleSelector[playerid] = true;
            RenderCharacterSelection(playerid);
        }
        else if (!SimpleSelector[playerid] && CharacterCreationStep[playerid] == CHARACTER_SKIN_STEP)
        {
            SimpleSelector[playerid] = true;
            ShowStarterSkins(playerid);
        }
        return 1;
    }
    if (!strcmp(cmdtext, "/characters", true) || !strcmp(cmdtext, "/switchchar", true))
    {
        if (AccountState[playerid] == ACCOUNT_AUTHENTICATED && CharacterReady[playerid])
        {
            AdminMenuOpen[playerid] = false;
            ShowCharacterSwitchMenu(playerid);
        }
        return 1;
    }
    return 0;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    return HandleSelectorClick(playerid, playertextid);
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (clickedid == INVALID_TEXT_DRAW && SelectorInteractive[playerid] && SelectorCount[playerid] > 0)
    {
        if (!SelectorCursorPending[playerid])
        {
            SelectorCursorPending[playerid] = true;
            SetTimerEx("RestoreSelectorCursor", 100, false, "iii", playerid, AccountSession[playerid], SelectorGeneration[playerid]);
        }
        return 1;
    }
    return 0;
}

// Suppress normal chat from unauthenticated players and from the selection world.
public OnPlayerText(playerid, text[])
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || !CharacterSpawned[playerid]) return 0;
    return 1;
}

public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
    if (CharacterSpawned[playerid]) LastCharacterCombat[playerid] = gettime();
    return 1;
}

public OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
    if (CharacterSpawned[playerid]) LastCharacterCombat[playerid] = gettime();
    return 1;
}
