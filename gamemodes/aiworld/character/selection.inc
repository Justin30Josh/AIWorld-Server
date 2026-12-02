// The selected slot is UI state only. LoadCharacter still checks ownership.
new CharacterSelectionCount[MAX_PLAYERS];
new CharacterSelectionIDs[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS];
new CharacterSelectionNames[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS][CHARACTER_NAME_LENGTH];
new CharacterSelectionGender[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS][7];
new CharacterSelectionAge[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS];
new CharacterSelectionCash[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS];
new CharacterSelectionSkin[MAX_PLAYERS][MAX_ACCOUNT_CHARACTERS];
new SelectedCharacterSlot[MAX_PLAYERS];

ShowSimpleCharacterList(playerid)
{
    new body[400], line[96], title[80];
    SimpleHubConfirm[playerid] = false;
    for (new i = 0; i < MAX_ACCOUNT_CHARACTERS; i++)
    {
        if (i < CharacterSelectionCount[playerid])
            format(line, sizeof(line), "%02d. %s - $%d", i + 1, CharacterSelectionNames[playerid][i], CharacterSelectionCash[playerid][i]);
        else format(line, sizeof(line), "%02d. Create character", i + 1);
        if (i != 0) strcat(body, "\n", sizeof(body));
        strcat(body, line, sizeof(body));
    }
    format(title, sizeof(title), "AIWorld | Simple mode - %d / %d slots", CharacterSelectionCount[playerid], MAX_ACCOUNT_CHARACTERS);
    ShowPlayerDialog(playerid, DIALOG_SIMPLE_HUB, DIALOG_STYLE_LIST, title, body, "Select", "Visual");
    return 1;
}

RenderCharacterSelection(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] ||
        CharacterCreationStep[playerid] != DIALOG_CHARACTER_SELECT) return 0;

    CloseSelector(playerid);
    SimpleHubConfirm[playerid] = false;
    if (SimpleSelector[playerid]) return ShowSimpleCharacterList(playerid);
    new subtitle[96], label[96];
    new selected = SelectedCharacterSlot[playerid];
    format(subtitle, sizeof(subtitle), "%s  -  %d / %d slots used", AccountName[playerid], CharacterSelectionCount[playerid], MAX_ACCOUNT_CHARACTERS);
    SelectorFrame(playerid, "Choose your character", subtitle);

    // Content stays inside x=96..544 and y=108..410 on the nominal canvas.
    SelectorRect(playerid, 96.0, 174.0, 192.0, 207.0, UI_CARD);
    SelectorText(playerid, 106.0, 181.0, "YOUR CHARACTERS", 0.18, UI_MUTED);
    for (new i = 0; i < MAX_ACCOUNT_CHARACTERS; i++)
    {
        new Float:y = 198.0 + float(i) * 45.0;
        SelectorRect(playerid, 104.0, y, 176.0, 39.0,
            i == selected ? UI_SECONDARY : UI_PREVIEW, i + 1);
        if (i == selected) SelectorRect(playerid, 108.0, y + 5.0, 2.0, 29.0, UI_ACCENT);
        format(label, sizeof(label), "%02d", i + 1);
        SelectorText(playerid, 116.0, y + 6.0, label, 0.18, i == selected ? UI_ACCENT : UI_MUTED);
        if (i < CharacterSelectionCount[playerid])
        {
            SelectorText(playerid, 138.0, y + 6.0, CharacterSelectionNames[playerid][i],
                strlen(CharacterSelectionNames[playerid][i]) > 18 ? 0.14 : 0.18, UI_WHITE);
            format(label, sizeof(label), "%s - Age %d", CharacterSelectionGender[playerid][i], CharacterSelectionAge[playerid][i]);
            SelectorText(playerid, 138.0, y + 22.0, label, 0.16, UI_MUTED);
        }
        else
        {
            SelectorText(playerid, 138.0, y + 6.0, "Available slot", 0.18, UI_WHITE);
            SelectorText(playerid, 138.0, y + 22.0, "Create a character", 0.16, UI_MUTED);
        }
    }
    SelectorButton(playerid, 104.0, 346.0, 176.0, "Simple mode", HUD_ACTION_SIMPLE, UI_SECONDARY);

    SelectorRect(playerid, 300.0, 174.0, 244.0, 207.0, UI_CARD);
    if (selected < CharacterSelectionCount[playerid])
    {
        SelectorModel(playerid, 372.0, 179.0, 100.0, 130.0, CharacterSelectionSkin[playerid][selected]);
        SelectorText(playerid, 422.0, 314.0, CharacterSelectionNames[playerid][selected],
            strlen(CharacterSelectionNames[playerid][selected]) > 18 ? 0.20 : 0.23, UI_WHITE, true);
        format(label, sizeof(label), "%s - Age %d - $%d", CharacterSelectionGender[playerid][selected],
            CharacterSelectionAge[playerid][selected], CharacterSelectionCash[playerid][selected]);
        SelectorText(playerid, 422.0, 330.0, label, 0.17, UI_ACCENT, true);
        if (CharacterSelectionIDs[playerid][selected] == LastPlayedCharacter[playerid])
            SelectorButton(playerid, 314.0, 346.0, 216.0, "Resume character", HUD_ACTION_ENTER);
        else SelectorButton(playerid, 314.0, 346.0, 216.0, "Enter world", HUD_ACTION_ENTER);
    }
    else
    {
        SelectorRect(playerid, 372.0, 179.0, 100.0, 130.0, UI_PREVIEW);
        SelectorText(playerid, 422.0, 217.0, "+", 0.60, UI_ACCENT, true);
        SelectorText(playerid, 422.0, 314.0, "A new story awaits", 0.22, UI_WHITE, true);
        SelectorText(playerid, 422.0, 330.0, "Identity / Appearance", 0.17, UI_MUTED, true);
        SelectorButton(playerid, 314.0, 346.0, 216.0, "Create character", HUD_ACTION_ENTER);
    }
    SelectorText(playerid, UI_CENTER_X, 388.0, "Simple mode: list view without previews", 0.15, UI_MUTED, true);
    SelectorText(playerid, UI_CENTER_X, 402.0, "/characters: switch  /  /simpleui: menu mode", 0.15, UI_MUTED, true);
    DisplaySelector(playerid);
    return 1;
}

// Fetch once when entering the hub. Selecting slots never queries MariaDB.
ShowCharacterSelectionFor(playerid, preferredCharacter)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] || AccountID[playerid] <= 0)
        return 0;

    new query[256];
    mysql_format(Database, query, sizeof(query),
        "SELECT id, character_name, gender, age, cash, skin FROM characters WHERE account_id = %d ORDER BY id LIMIT %d",
        AccountID[playerid], MAX_ACCOUNT_CHARACTERS);
    new Cache:result = mysql_query(Database, query);
    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 0;
    }
    CharacterSelectionCount[playerid] = cache_num_rows();
    SelectedCharacterSlot[playerid] = 0;
    for (new i = 0; i < MAX_ACCOUNT_CHARACTERS; i++)
    {
        CharacterSelectionIDs[playerid][i] = 0;
        CharacterSelectionNames[playerid][i][0] = EOS;
        CharacterSelectionGender[playerid][i][0] = EOS;
        CharacterSelectionAge[playerid][i] = 0;
        CharacterSelectionCash[playerid][i] = 0;
        CharacterSelectionSkin[playerid][i] = 0;
        if (i >= CharacterSelectionCount[playerid]) continue;
        cache_get_value_name_int(i, "id", CharacterSelectionIDs[playerid][i]);
        cache_get_value_name(i, "character_name", CharacterSelectionNames[playerid][i], CHARACTER_NAME_LENGTH);
        cache_get_value_name(i, "gender", CharacterSelectionGender[playerid][i], 7);
        cache_get_value_name_int(i, "age", CharacterSelectionAge[playerid][i]);
        cache_get_value_name_int(i, "cash", CharacterSelectionCash[playerid][i]);
        cache_get_value_name_int(i, "skin", CharacterSelectionSkin[playerid][i]);
        for (new j = 0; CharacterSelectionNames[playerid][i][j] != EOS; j++)
            if (CharacterSelectionNames[playerid][i][j] == '_') CharacterSelectionNames[playerid][i][j] = ' ';
        if (CharacterSelectionIDs[playerid][i] == preferredCharacter) SelectedCharacterSlot[playerid] = i;
    }
    cache_delete(result);
    CharacterCreationStep[playerid] = DIALOG_CHARACTER_SELECT;
    return RenderCharacterSelection(playerid);
}

ShowCharacterSelection(playerid)
{
    return ShowCharacterSelectionFor(playerid, LastPlayedCharacter[playerid]);
}

FocusCharacterSlot(playerid, slot)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] ||
        CharacterCreationStep[playerid] != DIALOG_CHARACTER_SELECT || slot < 0 || slot >= MAX_ACCOUNT_CHARACTERS) return 0;
    if (slot == SelectedCharacterSlot[playerid]) return 1;
    SelectedCharacterSlot[playerid] = slot;
    return RenderCharacterSelection(playerid);
}

ActivateCharacterSelection(playerid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] ||
        CharacterCreationStep[playerid] != DIALOG_CHARACTER_SELECT) return 0;
    new slot = SelectedCharacterSlot[playerid];
    if (slot < 0 || slot >= MAX_ACCOUNT_CHARACTERS) return 0;
    CloseSelector(playerid);
    return HandleCharacterSelection(playerid, slot);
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

// Native dialogs use the same cached slots and server-side ownership checks.
HandleSimpleSelectorDialog(playerid, dialogid, response, listitem)
{
    if (dialogid != DIALOG_SIMPLE_HUB && dialogid != DIALOG_SIMPLE_ENTER && dialogid != DIALOG_SIMPLE_SKINS) return 0;
    if (!SimpleSelector[playerid] || AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid]) return 1;
    if (dialogid == DIALOG_SIMPLE_SKINS)
    {
        if (CharacterCreationStep[playerid] != CHARACTER_SKIN_STEP) return 1;
        if (!response)
        {
            ShowCharacterAge(playerid);
            return 1;
        }
        new visible = StarterSkinCount(playerid) - StarterSkinPage[playerid] * SKINS_PER_PAGE;
        if (visible > SKINS_PER_PAGE) visible = SKINS_PER_PAGE;
        if (listitem >= 0 && listitem < visible)
        {
            new skin = GetStarterSkin(playerid, StarterSkinPage[playerid] * SKINS_PER_PAGE + listitem);
            if (skin >= 0) ShowCharacterReview(playerid, skin);
            else ShowStarterSkins(playerid);
            return 1;
        }
        if (listitem == visible) StarterSkinPage[playerid]--;
        else if (listitem == visible + 1) StarterSkinPage[playerid]++;
        else if (listitem == visible + 2) SimpleSelector[playerid] = false;
        ShowStarterSkins(playerid);
        return 1;
    }
    if (CharacterCreationStep[playerid] != DIALOG_CHARACTER_SELECT) return 1;
    if (dialogid == DIALOG_SIMPLE_ENTER)
    {
        if (!SimpleHubConfirm[playerid]) return 1;
        SimpleHubConfirm[playerid] = false;
        if (response) ActivateCharacterSelection(playerid);
        else RenderCharacterSelection(playerid);
        return 1;
    }
    if (SimpleHubConfirm[playerid]) return 1;
    if (!response)
    {
        SimpleSelector[playerid] = false;
        RenderCharacterSelection(playerid);
        return 1;
    }
    if (listitem < 0 || listitem >= MAX_ACCOUNT_CHARACTERS)
    {
        RenderCharacterSelection(playerid);
        return 1;
    }
    SelectedCharacterSlot[playerid] = listitem;
    SimpleHubConfirm[playerid] = true;
    new message[256];
    if (listitem < CharacterSelectionCount[playerid])
        format(message, sizeof(message), "%s\n%s - Age %d\nCash: $%d\n\nEnter the world?", CharacterSelectionNames[playerid][listitem], CharacterSelectionGender[playerid][listitem], CharacterSelectionAge[playerid][listitem], CharacterSelectionCash[playerid][listitem]);
    else format(message, sizeof(message), "Create a character in this available slot?");
    ShowPlayerDialog(playerid, DIALOG_SIMPLE_ENTER, DIALOG_STYLE_MSGBOX, "AIWorld | Confirm selection", message, "Continue", "Back");
    return 1;
}
