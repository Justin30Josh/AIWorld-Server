#define HUD_MAX_ITEMS 64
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

// AIWorld / PH Roleplay. Native 640 x 480 TextDraw canvas.
#define UI_BACKGROUND 0x0B111CFF
#define UI_CARD 0x151F2FFF
#define UI_PREVIEW 0x101826FF
#define UI_PRIMARY 0x315E9FFF
#define UI_SECONDARY 0x24344BFF
#define UI_MUTED 0xB3C2D4FF
#define UI_WHITE 0xF4F6FAFF
#define UI_ACCENT 0xF0CB73FF
#define UI_HOVER 0x587BB1FF

new PlayerText:SelectorItem[MAX_PLAYERS][HUD_MAX_ITEMS];
new SelectorAction[MAX_PLAYERS][HUD_MAX_ITEMS];
new SelectorCount[MAX_PLAYERS];
new SelectorGeneration[MAX_PLAYERS];
new bool:SelectorInteractive[MAX_PLAYERS];
new bool:SelectorCursorPending[MAX_PLAYERS];
new SelectorOpenedAt[MAX_PLAYERS];
new bool:SimpleSelector[MAX_PLAYERS];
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

CloseSelector(playerid)
{
    new count = SelectorCount[playerid];
    new bool:wasInteractive = SelectorInteractive[playerid];
    SelectorInteractive[playerid] = false;
    SelectorCount[playerid] = 0;
    SelectorGeneration[playerid]++;
    SelectorCursorPending[playerid] = false;
    for (new i = 0; i < count; i++)
    {
        PlayerTextDrawDestroy(playerid, SelectorItem[playerid][i]);
    }
    if (wasInteractive) CancelSelectTextDraw(playerid);
}

PlayerText:AddSelectorItem(playerid, Float:x, Float:y, const caption[], action)
{
    if (SelectorCount[playerid] >= HUD_MAX_ITEMS) return INVALID_PLAYER_TEXT_DRAW;
    new PlayerText:item = CreatePlayerTextDraw(playerid, x, y, caption);
    if (item == INVALID_PLAYER_TEXT_DRAW) return item;
    new index = SelectorCount[playerid]++;
    SelectorItem[playerid][index] = item;
    SelectorAction[playerid][index] = action;
    PlayerTextDrawSetSelectable(playerid, item, action != 0);
    return item;
}

// Sprites provide exact rectangular dimensions, independent of font size.
SelectorRect(playerid, Float:x, Float:y, Float:w, Float:h, colour, action = 0)
{
    new PlayerText:item = AddSelectorItem(playerid, x, y, "LD_SPAC:white", action);
    if (item == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, item, TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawTextSize(playerid, item, w, h);
    PlayerTextDrawColour(playerid, item, colour);
    return 1;
}

SelectorText(playerid, Float:x, Float:y, const caption[], Float:size = 0.20,
    colour = UI_WHITE, bool:center = false, TEXT_DRAW_FONT:font = TEXT_DRAW_FONT_1)
{
    new PlayerText:item = AddSelectorItem(playerid, x, y, caption, 0);
    if (item == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, item, font);
    PlayerTextDrawAlignment(playerid, item, center ? TEXT_DRAW_ALIGN_CENTRE : TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawLetterSize(playerid, item, size, size * 4.0);
    PlayerTextDrawColour(playerid, item, colour);
    PlayerTextDrawSetOutline(playerid, item, 0);
    PlayerTextDrawSetShadow(playerid, item, 0);
    PlayerTextDrawSetProportional(playerid, item, true);
    return 1;
}

SelectorButton(playerid, Float:x, Float:y, Float:w, const caption[], action, colour = UI_PRIMARY)
{
    SelectorRect(playerid, x, y, w, 26.0, colour, action);
    SelectorText(playerid, x + w / 2.0, y + 7.0, caption, 0.19, UI_WHITE, true);
    return 1;
}

// Wordmark, not a national flag. Native assets only.
SelectorBrand(playerid, Float:y)
{
    SelectorText(playerid, 320.0, y, "AIWORLD  /  PH ROLEPLAY", 0.22, UI_ACCENT, true);
}

SelectorFrame(playerid, const heading[], const subtitle[])
{
    // Leave the upper-left chat area free of meaningful custom UI content.
    SelectorRect(playerid, 0.0, 0.0, 640.0, 480.0, UI_BACKGROUND);
    SelectorBrand(playerid, 110.0);
    SelectorText(playerid, 320.0, 128.0, heading, 0.29, UI_WHITE, true, TEXT_DRAW_FONT_2);
    SelectorText(playerid, 320.0, 146.0, subtitle, 0.18, UI_MUTED, true);
    SelectorRect(playerid, 76.0, 163.0, 488.0, 1.0, UI_SECONDARY);
    return 1;
}

// Input remains in the client's native masked/input dialog. Keep its
// variable-size central area empty; do not put a TextDraw behind its text.
ShowMenuBackdrop(playerid, const heading[], const subtitle[])
{
    CloseSelector(playerid);
    if (SimpleSelector[playerid]) return 1;
    SelectorRect(playerid, 0.0, 0.0, 640.0, 480.0, UI_BACKGROUND);
    SelectorBrand(playerid, 110.0);
    SelectorText(playerid, 320.0, 130.0, heading, 0.29, UI_WHITE, true, TEXT_DRAW_FONT_2);
    SelectorText(playerid, 320.0, 152.0, subtitle, 0.18, UI_MUTED, true);
    SelectorRect(playerid, 288.0, 170.0, 64.0, 1.0, UI_ACCENT);
    SelectorText(playerid, 320.0, 352.0, "Your story. Your character. Your world.", 0.20, UI_ACCENT, true);
    SelectorText(playerid, 320.0, 369.0, "Philippine-inspired roleplay", 0.16, UI_MUTED, true);
    SelectorText(playerid, 320.0, 392.0, "F7: show or hide chat", 0.15, UI_MUTED, true);
    for (new i = 0; i < SelectorCount[playerid]; i++)
        PlayerTextDrawShow(playerid, SelectorItem[playerid][i]);
    return 1;
}

SelectorModel(playerid, Float:x, Float:y, Float:width, Float:height, skin, action = 0)
{
    new PlayerText:item = AddSelectorItem(playerid, x, y, "_", action);
    if (item == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, item, TEXT_DRAW_FONT_MODEL_PREVIEW);
    PlayerTextDrawTextSize(playerid, item, width, height);
    PlayerTextDrawBackgroundColour(playerid, item, UI_PREVIEW);
    PlayerTextDrawColour(playerid, item, 0xFFFFFFFF);
    PlayerTextDrawSetPreviewModel(playerid, item, skin);
    PlayerTextDrawSetPreviewRot(playerid, item, 0.0, 0.0, -8.0, 1.05);
    return 1;
}

DisplaySelector(playerid)
{
    SelectorOpenedAt[playerid] = GetTickCount();
    SelectorInteractive[playerid] = true;
    SelectTextDraw(playerid, UI_HOVER);
    for (new i = 0; i < SelectorCount[playerid]; i++)
        PlayerTextDrawShow(playerid, SelectorItem[playerid][i]);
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
    new subtitle[80];
    format(subtitle, sizeof(subtitle), "Appearance - %d styles - Page %d / %d", total, StarterSkinPage[playerid] + 1, pages);
    SelectorFrame(playerid, "Choose your appearance", subtitle);
    new label[32];
    for (new i = 0; i < SKINS_PER_PAGE; i++)
    {
        new skin = GetStarterSkin(playerid, StarterSkinPage[playerid] * SKINS_PER_PAGE + i);
        if (skin < 0) break;
        new Float:x = 76.0 + float(i) * 124.0;
        SelectorRect(playerid, x, 174.0, 116.0, 170.0, UI_CARD);
        SelectorModel(playerid, x + 13.0, 180.0, 90.0, 120.0, skin);
        format(label, sizeof(label), "Style %03d", skin);
        SelectorText(playerid, x + 58.0, 303.0, label, 0.18, UI_MUTED, true);
        SelectorButton(playerid, x + 7.0, 313.0, 102.0, "Select", HUD_ACTION_SKIN + i);
    }
    SelectorButton(playerid, 76.0, 356.0, 76.0, "Back", HUD_ACTION_BACK, UI_SECONDARY);
    SelectorButton(playerid, 160.0, 356.0, 112.0, "Simple mode", HUD_ACTION_SIMPLE, UI_SECONDARY);
    if (StarterSkinPage[playerid] > 0)
        SelectorButton(playerid, 372.0, 356.0, 92.0, "Previous", HUD_ACTION_PREV, UI_SECONDARY);
    if (StarterSkinPage[playerid] + 1 < pages)
        SelectorButton(playerid, 472.0, 356.0, 92.0, "Next", HUD_ACTION_NEXT, UI_SECONDARY);
    format(label, sizeof(label), "%d / %d", StarterSkinPage[playerid] + 1, pages);
    SelectorText(playerid, 320.0, 363.0, label, 0.18, UI_ACCENT, true);
    SelectorText(playerid, 320.0, 394.0, "Simple mode: list view without previews", 0.16, UI_MUTED, true);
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

forward RestoreSelectorCursor(playerid, session, generation);
public RestoreSelectorCursor(playerid, session, generation)
{
    if (IsPlayerConnected(playerid) && AccountSession[playerid] == session && SelectorGeneration[playerid] == generation && SelectorInteractive[playerid] && SelectorCount[playerid] > 0)
    {
        SelectorCursorPending[playerid] = false;
        SelectTextDraw(playerid, UI_HOVER);
    }
    return 1;
}
