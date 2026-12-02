// Shared native drawing primitives and menu lifecycle.
// Worst-case four-skin screen: fewer than 80 player TextDraws.
#define HUD_MAX_ITEMS 80

new PlayerText:SelectorItem[MAX_PLAYERS][HUD_MAX_ITEMS];
new SelectorAction[MAX_PLAYERS][HUD_MAX_ITEMS];
new SelectorCount[MAX_PLAYERS];
new SelectorGeneration[MAX_PLAYERS];
new bool:SelectorInteractive[MAX_PLAYERS];
new bool:SelectorCursorPending[MAX_PLAYERS];
new SelectorOpenedAt[MAX_PLAYERS];
new bool:SimpleSelector[MAX_PLAYERS];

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
    PlayerTextDrawLetterSize(playerid, item, size, size * UI_TEXT_RATIO);
    PlayerTextDrawColour(playerid, item, colour);
    PlayerTextDrawSetOutline(playerid, item, 0);
    PlayerTextDrawSetShadow(playerid, item, 0);
    PlayerTextDrawSetProportional(playerid, item, true);
    return 1;
}

SelectorButton(playerid, Float:x, Float:y, Float:w, const caption[], action, colour = UI_PRIMARY)
{
    SelectorRect(playerid, x, y, w, UI_BUTTON_HEIGHT, colour, action);
    SelectorText(playerid, x + w / 2.0, y + 7.0, caption, 0.18, UI_WHITE, true);
    return 1;
}

SelectorBrand(playerid, Float:y)
{
    SelectorText(playerid, UI_CENTER_X, y, "AIWORLD  /  PH ROLEPLAY", 0.21, UI_ACCENT, true);
}

SelectorFrame(playerid, const heading[], const subtitle[])
{
    SelectorRect(playerid, 0.0, 0.0, 640.0, 480.0, UI_BACKGROUND);
    SelectorBrand(playerid, UI_BRAND_Y);
    SelectorText(playerid, UI_CENTER_X, UI_TITLE_Y, heading, 0.28, UI_WHITE, true, TEXT_DRAW_FONT_2);
    SelectorText(playerid, UI_CENTER_X, UI_SUBTITLE_Y, subtitle, 0.18, UI_MUTED, true);
    SelectorRect(playerid, UI_SAFE_LEFT, 163.0, UI_SAFE_WIDTH, 1.0, UI_DIVIDER);
    return 1;
}

// Passive frame for native masked passwords, input lists and review dialogs.
// The dialog can change size on different clients: keep the center empty.
ShowMenuBackdrop(playerid, const heading[], const subtitle[])
{
    CloseSelector(playerid);
    if (SimpleSelector[playerid]) return 1;
    SelectorRect(playerid, 0.0, 0.0, 640.0, 480.0, UI_BACKGROUND);
    SelectorBrand(playerid, UI_BRAND_Y);
    SelectorText(playerid, UI_CENTER_X, UI_TITLE_Y, heading, 0.28, UI_WHITE, true, TEXT_DRAW_FONT_2);
    SelectorText(playerid, UI_CENTER_X, UI_SUBTITLE_Y, subtitle, 0.18, UI_MUTED, true);
    SelectorRect(playerid, 292.0, 164.0, 56.0, 1.0, UI_ACCENT);
    SelectorText(playerid, UI_CENTER_X, 376.0, "Your story. Your world.", 0.20, UI_ACCENT, true);
    SelectorText(playerid, UI_CENTER_X, UI_FOOTER_Y, "F7: show or hide chat", 0.15, UI_MUTED, true);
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
    PlayerTextDrawSetPreviewRot(playerid, item, 0.0, 0.0, -8.0, 0.95);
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
