#define HUD_MAX_ITEMS 64
#define HUD_ACTION_BACK 21
#define HUD_ACTION_PREV 22
#define HUD_ACTION_NEXT 23
#define HUD_ACTION_SKIN 30
#define CHARACTER_SKIN_STEP 1104
#define SKINS_PER_PAGE 4

#define UI_BACKGROUND 0x101820F8
#define UI_CARD 0x202B37FF
#define UI_PREVIEW 0x18232FFF
#define UI_PRIMARY 0x31675CFF
#define UI_SECONDARY 0x344353FF
#define UI_MUTED 0xACBBC9FF
#define UI_WHITE 0xF4F7FAFF
#define UI_ACCENT 0x8DD4BFFF

new PlayerText:SelectorItem[MAX_PLAYERS][HUD_MAX_ITEMS];
new SelectorAction[MAX_PLAYERS][HUD_MAX_ITEMS];
new SelectorCount[MAX_PLAYERS];
new SelectorGeneration[MAX_PLAYERS];
new bool:SelectorCursorPending[MAX_PLAYERS];
new SelectorOpenedAt[MAX_PLAYERS];
new PendingCharacterAge[MAX_PLAYERS];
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
    SelectorCount[playerid] = 0;
    SelectorGeneration[playerid]++;
    SelectorCursorPending[playerid] = false;
    for (new i = 0; i < count; i++)
    {
        PlayerTextDrawDestroy(playerid, SelectorItem[playerid][i]);
    }
    if (count > 0) CancelSelectTextDraw(playerid);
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

SelectorText(playerid, Float:x, Float:y, const caption[], Float:size = 0.24,
    colour = UI_WHITE, bool:center = false)
{
    new PlayerText:item = AddSelectorItem(playerid, x, y, caption, 0);
    if (item == INVALID_PLAYER_TEXT_DRAW) return 0;
    PlayerTextDrawFont(playerid, item, TEXT_DRAW_FONT_1);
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
    SelectorRect(playerid, x, y, w, 24.0, colour, action);
    SelectorText(playerid, x + w / 2.0, y + 6.0, caption, 0.24, UI_WHITE, true);
    return 1;
}

SelectorFrame(playerid, const heading[], const subtitle[])
{
    SelectorRect(playerid, 0.0, 0.0, 640.0, 448.0, 0x0A1119E8);
    SelectorRect(playerid, 44.0, 40.0, 552.0, 368.0, UI_BACKGROUND);
    SelectorRect(playerid, 44.0, 40.0, 552.0, 2.0, UI_ACCENT);
    SelectorText(playerid, 62.0, 55.0, "AIWORLD", 0.28, UI_ACCENT);
    SelectorText(playerid, 62.0, 74.0, heading, 0.43);
    SelectorText(playerid, 62.0, 96.0, subtitle, 0.24, UI_MUTED);
    SelectorRect(playerid, 62.0, 116.0, 516.0, 1.0, UI_SECONDARY);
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
    PlayerTextDrawSetPreviewRot(playerid, item, 0.0, 0.0, -12.0, 1.0);
    return 1;
}

DisplaySelector(playerid)
{
    SelectorOpenedAt[playerid] = GetTickCount();
    SelectTextDraw(playerid, UI_ACCENT);
    for (new i = 0; i < SelectorCount[playerid]; i++)
        PlayerTextDrawShow(playerid, SelectorItem[playerid][i]);
}

ShowStarterSkins(playerid)
{
    CloseSelector(playerid);
    CharacterCreationStep[playerid] = CHARACTER_SKIN_STEP;
    new total = StarterSkinCount(playerid);
    new pages = (total + SKINS_PER_PAGE - 1) / SKINS_PER_PAGE;
    if (StarterSkinPage[playerid] < 0) StarterSkinPage[playerid] = 0;
    if (StarterSkinPage[playerid] >= pages) StarterSkinPage[playerid] = pages - 1;
    new subtitle[80];
    format(subtitle, sizeof(subtitle), "%d civilian appearances | Page %d of %d", total, StarterSkinPage[playerid] + 1, pages);
    SelectorFrame(playerid, "Choose your appearance", subtitle);
    new label[32];
    for (new i = 0; i < SKINS_PER_PAGE; i++)
    {
        new skin = GetStarterSkin(playerid, StarterSkinPage[playerid] * SKINS_PER_PAGE + i);
        if (skin < 0) break;
        new Float:x = 62.0 + float(i) * 131.0;
        SelectorRect(playerid, x, 130.0, 123.0, 209.0, UI_CARD);
        SelectorModel(playerid, x + 5.0, 135.0, 113.0, 153.0, skin);
        format(label, sizeof(label), "Style %03d", skin);
        SelectorText(playerid, x + 61.5, 294.0, label, 0.25, UI_WHITE, true);
        SelectorButton(playerid, x + 7.0, 308.0, 109.0, "Choose", HUD_ACTION_SKIN + i);
    }
    SelectorButton(playerid, 62.0, 363.0, 86.0, "Back", HUD_ACTION_BACK, UI_SECONDARY);
    if (StarterSkinPage[playerid] > 0)
        SelectorButton(playerid, 369.0, 363.0, 98.0, "Previous", HUD_ACTION_PREV, UI_SECONDARY);
    if (StarterSkinPage[playerid] + 1 < pages)
        SelectorButton(playerid, 475.0, 363.0, 103.0, "Next", HUD_ACTION_NEXT, UI_SECONDARY);
    DisplaySelector(playerid);
}

HandleSelectorClick(playerid, PlayerText:playertextid)
{
    if (AccountState[playerid] != ACCOUNT_AUTHENTICATED || CharacterReady[playerid]) return 0;
    if (GetTickCount() - SelectorOpenedAt[playerid] < 350) return 1;
    for (new i = 0; i < SelectorCount[playerid]; i++)
    {
        if (SelectorItem[playerid][i] != playertextid) continue;
        new action = SelectorAction[playerid][i];
        if (action == 0) return 1;
        if (CharacterCreationStep[playerid] == DIALOG_CHARACTER_SELECT)
        {
            CloseSelector(playerid);
            HandleCharacterSelection(playerid, action - 1);
        }
        else if (CharacterCreationStep[playerid] == CHARACTER_SKIN_STEP)
        {
            if (action == HUD_ACTION_PREV || action == HUD_ACTION_NEXT)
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
                CreateCharacter(playerid, PendingCharacterAge[playerid], skin);
            }
        }
        return 1;
    }
    return 0;
}

forward RestoreSelectorCursor(playerid, session, generation);
public RestoreSelectorCursor(playerid, session, generation)
{
    if (IsPlayerConnected(playerid) && AccountSession[playerid] == session && SelectorGeneration[playerid] == generation && SelectorCount[playerid] > 0)
    {
        SelectorCursorPending[playerid] = false;
        SelectTextDraw(playerid, UI_ACCENT);
    }
    return 1;
}
