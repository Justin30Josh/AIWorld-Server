new CharacterSelectionCount[MAX_PLAYERS];
new CharacterSelectionIDs[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS];

ShowCharacterSelection(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid])
    {
        return 0;
    }

    new query[256];
    mysql_format(
        Database, query, sizeof(query),
        "SELECT id, character_name, gender, age, cash, skin FROM characters WHERE account_id = %d ORDER BY id LIMIT %d",
        AccountID[playerid], MAX_ACCOUNT_CHARACTERS
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 0;
    }

    CharacterSelectionCount[playerid] = cache_num_rows();

    CloseSelector(playerid);
    CharacterCreationStep[playerid] = DIALOG_CHARACTER_SELECT;
    new subtitle[96];
    format(subtitle, sizeof(subtitle), "%s  |  %d / %d slots used", AccountName[playerid], CharacterSelectionCount[playerid], MAX_ACCOUNT_CHARACTERS);
    SelectorFrame(playerid, "Your characters", subtitle);
    new name[CHARACTER_NAME_LENGTH], gender[7], age, cash, skin, label[64];
    for (new i = 0; i < MAX_ACCOUNT_CHARACTERS; i++)
    {
        new Float:x = 62.0 + float(i) * 175.0;
        SelectorRect(playerid, x, 130.0, 166.0, 218.0, UI_CARD);
        format(label, sizeof(label), "SLOT %02d", i + 1);
        SelectorText(playerid, x + 10.0, 136.0, label, 0.20, UI_MUTED);
        if (i < CharacterSelectionCount[playerid])
        {
            cache_get_value_name_int(i, "id", CharacterSelectionIDs[playerid][i]);
            cache_get_value_name(i, "character_name", name, sizeof(name));
            cache_get_value_name(i, "gender", gender, sizeof(gender));
            cache_get_value_name_int(i, "age", age);
            cache_get_value_name_int(i, "cash", cash);
            cache_get_value_name_int(i, "skin", skin);
            SelectorModel(playerid, x + 6.0, 150.0, 154.0, 117.0, skin);
            SelectorText(playerid, x + 83.0, 274.0, name, 0.25, UI_WHITE, true);
            format(label, sizeof(label), "%s | Age %d", gender, age);
            SelectorText(playerid, x + 83.0, 288.0, label, 0.23, UI_MUTED, true);
            format(label, sizeof(label), "$%d", cash);
            SelectorText(playerid, x + 83.0, 301.0, label, 0.23, UI_ACCENT, true);
            if (CharacterSelectionIDs[playerid][i] == LastPlayedCharacter[playerid])
                SelectorButton(playerid, x + 8.0, 316.0, 150.0, "Resume", i + 1);
            else SelectorButton(playerid, x + 8.0, 316.0, 150.0, "Play", i + 1);
        }
        else
        {
            SelectorText(playerid, x + 83.0, 197.0, "+", 0.85, UI_MUTED, true);
            SelectorText(playerid, x + 83.0, 242.0, "Empty slot", 0.28, UI_MUTED, true);
            SelectorButton(playerid, x + 8.0, 316.0, 150.0, "Create character", i + 1);
        }
    }
    cache_delete(result);
    SelectorRect(playerid, 62.0, 359.0, 516.0, 1.0, UI_SECONDARY);
    SelectorText(playerid, 62.0, 370.0, "Your account stays signed in.", 0.24, UI_MUTED);
    SelectorText(playerid, 62.0, 383.0, "Use /characters while playing to return here.", 0.22, UI_MUTED);
    DisplaySelector(playerid);
    return 1;
}

bool:CanCreateCharacter(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] || AccountID[playerid] <= 0) return false;
    new query[128];
    mysql_format(Database, query, sizeof(query),
        "SELECT COUNT(*) AS total FROM characters WHERE account_id = %d",
        AccountID[playerid]);

    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return false;
    }

    new total;
    cache_get_value_name_int(0, "total", total);
    cache_delete(result);

    if (total >= MAX_ACCOUNT_CHARACTERS)
    {
        SendClientMessage(playerid, -1, "All character slots are occupied.");
        return false;
    }
    return true;
}

HandleCharacterSelection(playerid, listitem)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] || CharacterCreationStep[playerid] != DIALOG_CHARACTER_SELECT) return 0;
    if (listitem >= 0 && listitem < CharacterSelectionCount[playerid])
    {
        LoadCharacter(playerid, CharacterSelectionIDs[playerid][listitem]);
        return 1;
    }

    if (listitem >= CharacterSelectionCount[playerid] && listitem < MAX_ACCOUNT_CHARACTERS)
    {
        if (CanCreateCharacter(playerid))
        {
            ResetCharacter(playerid);
            ShowCharacterName(playerid);
        }
        else if (AccountState[playerid] == ACCOUNT_AUTHENTICATED)
        {
            ShowCharacterSelection(playerid);
        }
        return 1;
    }

    ShowCharacterSelection(playerid);
    return 1;
}
