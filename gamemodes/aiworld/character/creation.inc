#define DIALOG_CHARACTER_NAME 1100
#define DIALOG_CHARACTER_GENDER 1101
#define DIALOG_CHARACTER_AGE 1102

bool:IsValidCharacterName(const name[])
{
    new length = strlen(name);
    new underscores = 0;

    if (length < 3 || length >= CHARACTER_NAME_LENGTH)
    {
        return false;
    }

    if (name[0] == '_' || name[length - 1] == '_')
    {
        return false;
    }

    for (new i = 0; i < length; i++)
    {
        if (name[i] == '_')
        {
            underscores++;
        }
        else if (!((name[i] >= 'A' && name[i] <= 'Z') ||
                   (name[i] >= 'a' && name[i] <= 'z')))
        {
            return false;
        }
    }

    return underscores == 1;
}

ShowCharacterName(playerid)
{
    CharacterCreationStep[playerid] = DIALOG_CHARACTER_NAME;

    ShowPlayerDialog(
        playerid,
        DIALOG_CHARACTER_NAME,
        DIALOG_STYLE_INPUT,
        "AIWorld - Character Creation",
        "Enter your character's first and last name.\n\nFormat: First_Last\nExample: Juan_DelaCruz\nLetters only, separated by one underscore.",
        "Next",
        "Back"
    );
}

ShowCharacterGender(playerid)
{
    CharacterCreationStep[playerid] = DIALOG_CHARACTER_GENDER;

    ShowPlayerDialog(
        playerid,
        DIALOG_CHARACTER_GENDER,
        DIALOG_STYLE_LIST,
        "AIWorld - Gender",
        "Male\nFemale",
        "Next",
        "Back"
    );
}

ShowCharacterAge(playerid)
{
    CharacterCreationStep[playerid] = DIALOG_CHARACTER_AGE;

    ShowPlayerDialog(
        playerid,
        DIALOG_CHARACTER_AGE,
        DIALOG_STYLE_INPUT,
        "AIWorld - Age",
        "Enter your character's age (18 to 80).",
        "Next",
        "Back"
    );
}

SubmitCharacterName(playerid, const name[])
{
    if (!IsValidCharacterName(name))
    {
        SendClientMessage(playerid, -1, "Invalid name. Use the First_Last format (3 to 24 characters).");
        ShowCharacterName(playerid);
        return 1;
    }

    new query[384];
    mysql_format(Database, query, sizeof(query), "SELECT id FROM characters WHERE character_name = '%e' UNION ALL SELECT id FROM accounts WHERE username = '%e' LIMIT 1", name, name);
    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 1;
    }

    new rows = cache_num_rows();
    cache_delete(result);

    if (rows > 0)
    {
        SendClientMessage(playerid, -1, "That name is already used by an account or character.");
        ShowCharacterName(playerid);
        return 1;
    }

    format(CharacterName[playerid], CHARACTER_NAME_LENGTH, "%s", name);
    ShowCharacterGender(playerid);
    return 1;
}

SubmitCharacterAge(playerid, const ageText[])
{
    if (strlen(ageText) != 2 || ageText[0] < '0' || ageText[0] > '9' || ageText[1] < '0' || ageText[1] > '9')
    {
        SendClientMessage(playerid, -1, "Enter a valid age from 18 to 80.");
        ShowCharacterAge(playerid);
        return 1;
    }

    new age = strval(ageText);

    if (age < 18 || age > 80)
    {
        SendClientMessage(playerid, -1, "Age must be between 18 and 80.");
        ShowCharacterAge(playerid);
        return 1;
    }

    PendingCharacterAge[playerid] = age;
    StarterSkinPage[playerid] = 0;
    ShowStarterSkins(playerid);
    return 1;
}

CreateCharacter(playerid, age, skin)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid] ||
        CharacterCreationStep[playerid] != CHARACTER_SKIN_STEP || age < 18 || age > 80 ||
        !IsValidCharacterName(CharacterName[playerid])) return 0;

    new bool:validSkin = false;
    for (new i = 0; i < StarterSkinCount(playerid); i++)
    {
        if (GetStarterSkin(playerid, i) == skin) { validSkin = true; break; }
    }
    if (!validSkin)
    {
        ShowStarterSkins(playerid);
        return 0;
    }

    // Check the slot limit again before writing a new character.
    if (!CanCreateCharacter(playerid))
    {
        if (AccountState[playerid] == ACCOUNT_AUTHENTICATED)
        {
            ShowCharacterSelection(playerid);
        }
        return 1;
    }

    new gender[7];

    if (CharacterGender[playerid] == 0)
    {
        format(gender, sizeof(gender), "Male");
    }
    else
    {
        format(gender, sizeof(gender), "Female");
    }

    // Recheck both namespaces immediately before insertion, including after skin selection.
    new nameQuery[384];
    mysql_format(Database, nameQuery, sizeof(nameQuery), "SELECT id FROM characters WHERE character_name = '%e' UNION ALL SELECT id FROM accounts WHERE username = '%e' LIMIT 1", CharacterName[playerid], CharacterName[playerid]);
    new Cache:nameResult = mysql_query(Database, nameQuery);
    if (nameResult == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 1;
    }
    new nameRows = cache_num_rows();
    cache_delete(nameResult);
    if (nameRows > 0)
    {
        SendClientMessage(playerid, -1, "This name is already used by an account or character. Choose another name.");
        ShowCharacterName(playerid);
        return 1;
    }

    // The existing database supplies the initial cash, health and location.
    new query[512];
    mysql_format(
        Database,
        query,
        sizeof(query),
        "INSERT INTO characters (account_id, character_name, gender, age, skin) VALUES (%d, '%e', '%e', %d, %d)",
        AccountID[playerid],
        CharacterName[playerid],
        gender,
        age,
        skin
    );

    new Cache:result = mysql_query(Database, query);

    if (result == MYSQL_INVALID_CACHE)
    {
        ShowAccountError(playerid);
        return 1;
    }

    new insertedID = cache_insert_id();
    cache_delete(result);

    if (insertedID <= 0)
    {
        ShowAccountError(playerid);
        return 1;
    }

    SendClientMessage(playerid, -1, "Your character has been created successfully!");
    ResetCharacter(playerid);
    ShowCharacterSelection(playerid);
    return 1;
}

HandleCharacterDialog(playerid, dialogid, response, listitem, const inputtext[])
{
    if (dialogid < DIALOG_CHARACTER_NAME || dialogid > DIALOG_CHARACTER_AGE)
    {
        return 0;
    }

    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED ||
        CharacterReady[playerid] ||
        CharacterCreationStep[playerid] != dialogid)
    {
        return 1;
    }

    switch (dialogid)
    {
        case DIALOG_CHARACTER_NAME:
        {
            if (!response)
            {
                ResetCharacter(playerid);
                ShowCharacterSelection(playerid);
                return 1;
            }
            SubmitCharacterName(playerid, inputtext);
        }
        case DIALOG_CHARACTER_GENDER:
        {
            if (!response)
            {
                ShowCharacterName(playerid);
                return 1;
            }
            if (listitem != 0 && listitem != 1)
            {
                ShowCharacterGender(playerid);
                return 1;
            }
            CharacterGender[playerid] = listitem;
            ShowCharacterAge(playerid);
        }
        case DIALOG_CHARACTER_AGE:
        {
            if (!response)
            {
                ShowCharacterGender(playerid);
                return 1;
            }
            SubmitCharacterAge(playerid, inputtext);
        }
    }
    return 1;
}
