#define DIALOG_SWITCH_CHARACTER 1105
#define CHARACTER_SWITCH_COOLDOWN 15
#define CHARACTER_COMBAT_COOLDOWN 30

new LastCharacterSwitch[MAX_PLAYERS];
new LastCharacterCombat[MAX_PLAYERS];
new bool:SwitchConfirmation[MAX_PLAYERS];

PutInSelectionMode(playerid)
{
    ResetPlayerWeapons(playerid);
    ResetPlayerMoney(playerid);
    TogglePlayerSpectating(playerid, true);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 1000 + playerid);
    SetPlayerCameraPos(playerid, 1480.0, -1750.0, 70.0);
    SetPlayerCameraLookAt(playerid, 1480.0, -1650.0, 20.0);
}

bool:ReleaseCharacterName(playerid)
{
    // A temporary connection name avoids reserving another character's name.
    new name[MAX_PLAYER_NAME + 1], current[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, current, sizeof(current));
    for (new i = 0; i < 20; i++)
    {
        format(name, sizeof(name), "AIW_Login_%d_%d", playerid, i);
        if (!strcmp(current, name, true) || SetPlayerName(playerid, name) == 1) return true;
    }
    return false;
}

bool:CanSwitchCharacter(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || !CharacterReady[playerid] || !CharacterSpawned[playerid]) return false;
    new Float:health;
    GetPlayerHealth(playerid, health);
    if (GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || health <= 0.0)
    {
        SendClientMessage(playerid, -1, "You must be alive and on foot to switch characters.");
        return false;
    }
    new now = gettime();
    if (now - LastCharacterCombat[playerid] < CHARACTER_COMBAT_COOLDOWN)
    {
        SendClientMessage(playerid, -1, "Wait 30 seconds after combat before switching characters.");
        return false;
    }
    if (now - LastCharacterSwitch[playerid] < CHARACTER_SWITCH_COOLDOWN)
    {
        SendClientMessage(playerid, -1, "Please wait before switching characters again.");
        return false;
    }
    return true;
}

ShowCharacterSwitchMenu(playerid)
{
    if (!CanSwitchCharacter(playerid) || SwitchConfirmation[playerid]) return 0;
    SwitchConfirmation[playerid] = true;
    ShowPlayerDialog(playerid, DIALOG_SWITCH_CHARACTER, DIALOG_STYLE_MSGBOX,
        "AIWorld | Characters", "{E8BF6A}Return to character selection?{FFFFFF}\n\nYour progress will be saved.\nYou will stay signed in to this account.",
        "Continue", "Cancel");
    return 1;
}

SwitchCharacter(playerid)
{
    if (!CanSwitchCharacter(playerid)) return 0;
    if (!SaveCharacter(playerid))
    {
        SendClientMessage(playerid, -1, "Unable to save your character. Please try again later.");
        return 0;
    }
    if (!ReleaseCharacterName(playerid))
    {
        SendClientMessage(playerid, -1, "Unable to release your character name. Please try again.");
        return 0;
    }

    // Duty belongs to the current play session, not to character data.
    AdminDuty[playerid] = false;
    AdminMenuOpen[playerid] = false;
    LastPlayedCharacter[playerid] = CharacterID[playerid];
    LastCharacterSwitch[playerid] = gettime();
    CloseSelector(playerid);
    ResetCharacter(playerid);
    PutInSelectionMode(playerid);
    // AccountID, AccountName, AccountState and AccountSession remain unchanged.
    ShowCharacterSelection(playerid);
    return 1;
}

HandleCharacterSwitchDialog(playerid, dialogid, response)
{
    if (dialogid != DIALOG_SWITCH_CHARACTER) return 0;
    if (!SwitchConfirmation[playerid]) return 1;
    SwitchConfirmation[playerid] = false;
    if (response) SwitchCharacter(playerid);
    return 1;
}
