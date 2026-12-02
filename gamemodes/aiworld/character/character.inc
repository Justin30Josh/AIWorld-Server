LoadCharacter(playerid, characterid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] || characterid <= 0)
    {
        return 0;
    }

    new query[256];
    mysql_format(
        Database,
        query,
        sizeof(query),
        "SELECT * FROM characters WHERE account_id = %d AND id = %d LIMIT 1",
        AccountID[playerid],
        characterid
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 0;
    }

    if (cache_num_rows() == 0)
    {
        cache_delete(result);
        SendClientMessage(playerid, -1, "Character not found. Please select again.");
        ShowCharacterSelection(playerid);
        return 1;
    }

    cache_get_value_name_int(0, "id", CharacterID[playerid]);
    cache_get_value_name(0, "character_name", CharacterName[playerid], CHARACTER_NAME_LENGTH);
    cache_get_value_name_int(0, "skin", CharacterSkin[playerid]);
    cache_get_value_name_int(0, "cash", CharacterCash[playerid]);
    cache_get_value_name_float(0, "health", CharacterHealth[playerid]);
    cache_get_value_name_float(0, "armor", CharacterArmor[playerid]);
    cache_get_value_name_float(0, "position_x", CharacterX[playerid]);
    cache_get_value_name_float(0, "position_y", CharacterY[playerid]);
    cache_get_value_name_float(0, "position_z", CharacterZ[playerid]);
    cache_get_value_name_float(0, "facing_angle", CharacterAngle[playerid]);
    cache_get_value_name_int(0, "interior", CharacterInterior[playerid]);
    cache_get_value_name_int(0, "virtual_world", CharacterWorld[playerid]);

    cache_delete(result);

    if (CharacterHealth[playerid] <= 0.0)
    {
        CharacterHealth[playerid] = 100.0;
    }

    // Keep AccountName unchanged; only change the visible game nickname.
    new currentName[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, currentName, sizeof(currentName));

    if (strcmp(currentName, CharacterName[playerid], true) != 0)
    {
        if (SetPlayerName(playerid, CharacterName[playerid]) != 1)
        {
            SendClientMessage(playerid, -1, "This name is currently unavailable. Select another character or try again later.");
            ResetCharacter(playerid);
            ShowCharacterSelection(playerid);
            return 0;
        }
    }

    EnterWorld(playerid);
    return 1;
}

SaveCharacter(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || !CharacterReady[playerid] || CharacterID[playerid] <= 0 || AccountID[playerid] <= 0)
    {
        return 0;
    }

    // Capture live data only if the character has actually spawned.
    if (CharacterSpawned[playerid])
    {
        new Float:x, Float:y, Float:z;

        if (GetPlayerPos(playerid, x, y, z))
        {
            CharacterX[playerid] = x;
            CharacterY[playerid] = y;
            CharacterZ[playerid] = z;
            GetPlayerFacingAngle(playerid, CharacterAngle[playerid]);
            GetPlayerHealth(playerid, CharacterHealth[playerid]);
            GetPlayerArmour(playerid, CharacterArmor[playerid]);
            CharacterSkin[playerid] = GetPlayerSkin(playerid);
            CharacterCash[playerid] = GetPlayerMoney(playerid);
            CharacterInterior[playerid] = GetPlayerInterior(playerid);
            CharacterWorld[playerid] = GetPlayerVirtualWorld(playerid);
        }
    }

    new query[768];
    mysql_format(
        Database,
        query,
        sizeof(query),
        "UPDATE characters SET skin = %d, cash = %d, health = %f, armor = %f, position_x = %f, position_y = %f, position_z = %f, facing_angle = %f, interior = %d, virtual_world = %d WHERE id = %d AND account_id = %d",
        CharacterSkin[playerid],
        CharacterCash[playerid],
        CharacterHealth[playerid],
        CharacterArmor[playerid],
        CharacterX[playerid],
        CharacterY[playerid],
        CharacterZ[playerid],
        CharacterAngle[playerid],
        CharacterInterior[playerid],
        CharacterWorld[playerid],
        CharacterID[playerid],
        AccountID[playerid]
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        printf("[CHARACTER] Failed to save character ID %d.", CharacterID[playerid]);
        return 0;
    }

    cache_delete(result);
    return 1;
}

forward AutoSaveCharacters();

public AutoSaveCharacters()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid) && CharacterReady[playerid])
        {
            SaveCharacter(playerid);
        }
    }
    return 1;
}
