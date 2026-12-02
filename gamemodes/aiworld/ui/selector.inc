#define HUD_ACTION_BACK 21
#define HUD_ACTION_PREV 22
#define HUD_ACTION_NEXT 23
#define HUD_ACTION_ENTER 24
#define HUD_ACTION_SIMPLE 25
#define DIALOG_SIMPLE_HUB 1120
#define DIALOG_SIMPLE_ENTER 1121
#define DIALOG_SIMPLE_SKINS 1122
#define HUD_ACTION_SKIN 30
#define CHARACTER_SKIN_STEP 1104
#define DIALOG_CHARACTER_CONFIRM 1106
#define SKINS_PER_PAGE 4


new bool:SimpleHubConfirm[MAX_PLAYERS];
new PendingCharacterAge[MAX_PLAYERS];
new PendingStarterSkin[MAX_PLAYERS];
new StarterSkinPage[MAX_PLAYERS];

new const MaleStarterSkins[] = {
    26, 32, 33, 34, 36, 37, 43, 44, 45, 46, 47, 48,
    51, 52, 57, 58, 59, 60, 66, 67, 72, 73, 94, 95,
    96, 98, 99, 101, 128, 132, 133, 136, 147, 154, 158, 159,
    160, 161, 162, 170, 181, 183, 184, 185, 186, 187, 188, 200,
    202, 221, 222, 223, 227, 228, 229, 235, 236, 241, 242, 250
};
new const FemaleStarterSkins[] = {
    12, 13, 31, 38, 39, 40, 41, 54, 55, 56, 69, 129,
    130, 131, 138, 139, 140, 141, 148, 150, 151, 157, 169, 196,
    197, 198, 199, 201, 215, 216, 218, 219, 224, 225, 226, 231,
    232, 233, 263
};

StarterSkinCount(playerid)
{
    if (CharacterGender[playerid] == 0) return sizeof(MaleStarterSkins);
    return sizeof(FemaleStarterSkins);
}

GetStarterSkin(playerid, index)
{
    if (index < 0 || index >= StarterSkinCount(playerid)) return -1;
    if (CharacterGender[playerid] == 0) return MaleStarterSkins[index];
    return FemaleStarterSkins[index];
}

// A native list fallback for clients which cannot render model previews.
ShowSimpleSkinList(playerid)
{
    new body[400], line[48], title[80];
    new total = StarterSkinCount(playerid);
    new pages = (total + SKINS_PER_PAGE - 1) / SKINS_PER_PAGE;
    for (new i = 0; i < SKINS_PER_PAGE; i++)
    {
        new skin = GetStarterSkin(playerid, StarterSkinPage[playerid] * SKINS_PER_PAGE + i);
        if (skin < 0) break;
        format(line, sizeof(line), "Style %03d\n", skin);
        strcat(body, line, sizeof(body));
    }
    strcat(body, "Previous page\nNext page\nVisual previews", sizeof(body));
    format(title, sizeof(title), "AIWorld | Simple styles %d / %d", StarterSkinPage[playerid] + 1, pages);
    ShowPlayerDialog(playerid, DIALOG_SIMPLE_SKINS, DIALOG_STYLE_LIST, title, body, "Select", "Back");
    return 1;
}

ShowStarterSkins(playerid)
{
    CloseSelector(playerid);
    CharacterCreationStep[playerid] = CHARACTER_SKIN_STEP;
    new total = StarterSkinCount(playerid);
    new pages = (total + SKINS_PER_PAGE - 1) / SKINS_PER_PAGE;
    if (StarterSkinPage[playerid] < 0) StarterSkinPage[playerid] = 0;
    if (StarterSkinPage[playerid] >= pages) StarterSkinPage[playerid] = pages - 1;
    if (SimpleSelector[playerid]) return ShowSimpleSkinList(playerid);
    new subtitle[96];
    format(subtitle, sizeof(subtitle), "Step 4 of 5 - Appearance - %d styles", total);
    SelectorFrame(playerid, "Choose your appearance", subtitle);
    new label[32];
    for (new i = 0; i < SKINS_PER_PAGE; i++)
    {
        new skin = GetStarterSkin(playerid, StarterSkinPage[playerid] * SKINS_PER_PAGE + i);
        if (skin < 0) break;
        new Float:x = UI_SAFE_LEFT + float(i) * 114.0;
        SelectorRect(playerid, x, 174.0, 106.0, 169.0, UI_CARD);
        SelectorModel(playerid, x + 9.0, 180.0, 88.0, 116.0, skin);
        format(label, sizeof(label), "Style %03d", skin);
        SelectorText(playerid, x + 53.0, 299.0, label, 0.17, UI_MUTED, true);
        SelectorButton(playerid, x + 6.0, 313.0, 94.0, "Select", HUD_ACTION_SKIN + i);
    }
    SelectorButton(playerid, 96.0, 355.0, 66.0, "Back", HUD_ACTION_BACK, UI_SECONDARY);
    SelectorButton(playerid, 170.0, 355.0, 106.0, "Simple mode", HUD_ACTION_SIMPLE, UI_SECONDARY);
    if (StarterSkinPage[playerid] > 0)
        SelectorButton(playerid, 364.0, 355.0, 86.0, "Previous", HUD_ACTION_PREV, UI_SECONDARY);
    if (StarterSkinPage[playerid] + 1 < pages)
        SelectorButton(playerid, 458.0, 355.0, 86.0, "Next", HUD_ACTION_NEXT, UI_SECONDARY);
    format(label, sizeof(label), "%d / %d", StarterSkinPage[playerid] + 1, pages);
    SelectorText(playerid, UI_CENTER_X, 362.0, label, 0.18, UI_ACCENT, true);
    SelectorText(playerid, UI_CENTER_X, UI_FOOTER_Y, "Simple mode: list view without previews", 0.15, UI_MUTED, true);
    DisplaySelector(playerid);
    return 1;
}

HandleSelectorClick(playerid, PlayerText:playertextid)
{
    if (!SelectorInteractive[playerid] || AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid]) return 0;
    if (GetTickCount() - SelectorOpenedAt[playerid] < 350) return 1;
    for (new i = 0; i < SelectorCount[playerid]; i++)
    {
        if (SelectorItem[playerid][i] != playertextid) continue;
        new action = SelectorAction[playerid][i];
        if (action == 0) return 1;
        if (CharacterCreationStep[playerid] == DIALOG_CHARACTER_SELECT)
        {
            if (action >= 1 && action <= MAX_ACCOUNT_CHARACTERS)
                FocusCharacterSlot(playerid, action - 1);
            else if (action == HUD_ACTION_ENTER)
                ActivateCharacterSelection(playerid);
            else if (action == HUD_ACTION_SIMPLE)
            {
                SimpleSelector[playerid] = true;
                RenderCharacterSelection(playerid);
            }
        }
        else if (CharacterCreationStep[playerid] == CHARACTER_SKIN_STEP)
        {
            if (action == HUD_ACTION_SIMPLE)
            {
                SimpleSelector[playerid] = true;
                ShowStarterSkins(playerid);
            }
            else if (action == HUD_ACTION_PREV || action == HUD_ACTION_NEXT)
            {
                if (action == HUD_ACTION_PREV) StarterSkinPage[playerid]--;
                else StarterSkinPage[playerid]++;
                ShowStarterSkins(playerid);
            }
            else if (action == HUD_ACTION_BACK)
            {
                CloseSelector(playerid);
                ShowCharacterAge(playerid);
            }
            else if (action >= HUD_ACTION_SKIN && action < HUD_ACTION_SKIN + SKINS_PER_PAGE)
            {
                new skin = GetStarterSkin(playerid, StarterSkinPage[playerid] * SKINS_PER_PAGE + action - HUD_ACTION_SKIN);
                if (skin < 0) return 1;
                CloseSelector(playerid);
                ShowCharacterReview(playerid, skin);
            }
        }
        return 1;
    }
    return 0;
}

