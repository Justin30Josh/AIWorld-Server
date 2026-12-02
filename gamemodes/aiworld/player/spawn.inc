SetupPlayerSpawn()
{
    AddPlayerClass(
        0,
        CHARACTER_START_X,
        CHARACTER_START_Y,
        CHARACTER_START_Z,
        CHARACTER_START_ANGLE,
        WEAPON_FIST, 0,
        WEAPON_FIST, 0,
        WEAPON_FIST, 0
    );
}

PrepareCharacterSpawn(playerid)
{
    SetSpawnInfo(
        playerid,
        NO_TEAM,
        CharacterSkin[playerid],
        CharacterX[playerid],
        CharacterY[playerid],
        CharacterZ[playerid],
        CharacterAngle[playerid],
        WEAPON_FIST, 0,
        WEAPON_FIST, 0,
        WEAPON_FIST, 0
    );
}

EnterWorld(playerid)
{
    CharacterReady[playerid] = true;
    CharacterCreationStep[playerid] = 0;

    PrepareCharacterSpawn(playerid);
    TogglePlayerSpectating(playerid, false);
}

ApplyCharacterSpawn(playerid)
{
    SetPlayerVirtualWorld(playerid, CharacterWorld[playerid]);
    SetPlayerInterior(playerid, CharacterInterior[playerid]);
    SetPlayerPos(playerid, CharacterX[playerid], CharacterY[playerid], CharacterZ[playerid]);
    SetPlayerFacingAngle(playerid, CharacterAngle[playerid]);
    SetPlayerSkin(playerid, CharacterSkin[playerid]);
    SetPlayerHealth(playerid, CharacterHealth[playerid]);
    SetPlayerArmour(playerid, CharacterArmor[playerid]);

    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, CharacterCash[playerid]);
    SetCameraBehindPlayer(playerid);

    CharacterSpawned[playerid] = true;

    new message[96];
    format(message, sizeof(message), "Welcome to AIWorld, %s!", CharacterName[playerid]);
    SendClientMessage(playerid, -1, message);
    SendClientMessage(playerid, -1, "Use /characters to switch characters.");
    SendClientMessage(playerid, -1, "Use /simpleui to switch between visual and simple menus.");
    if (AdminLevel[playerid] > 0) SendClientMessage(playerid, 0xE8BF6AFF, "Staff tools: /admin. Use /aduty to begin or end duty.");
    SendClientMessage(playerid, -1, "Need staff assistance? Use /report followed by your message.");
}

PrepareCharacterRespawn(playerid)
{
    CharacterCash[playerid] = GetPlayerMoney(playerid);
    CharacterSpawned[playerid] = false;
    CharacterHealth[playerid] = 100.0;
    CharacterArmor[playerid] = 0.0;
    CharacterX[playerid] = CHARACTER_START_X;
    CharacterY[playerid] = CHARACTER_START_Y;
    CharacterZ[playerid] = CHARACTER_START_Z;
    CharacterAngle[playerid] = CHARACTER_START_ANGLE;
    CharacterInterior[playerid] = 0;
    CharacterWorld[playerid] = 0;

    PrepareCharacterSpawn(playerid);
}
