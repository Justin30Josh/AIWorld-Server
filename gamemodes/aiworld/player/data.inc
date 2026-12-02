#define CHARACTER_NAME_LENGTH 25
#define CHARACTER_START_X 2495.0
#define CHARACTER_START_Y -1687.0
#define CHARACTER_START_Z 13.5
#define CHARACTER_START_ANGLE 0.0

new LastPlayedCharacter[MAX_PLAYERS];
new CharacterID[MAX_PLAYERS];
new CharacterName[MAX_PLAYERS][CHARACTER_NAME_LENGTH];
new CharacterSkin[MAX_PLAYERS];
new CharacterCash[MAX_PLAYERS];
new Float:CharacterHealth[MAX_PLAYERS];
new Float:CharacterArmor[MAX_PLAYERS];
new Float:CharacterX[MAX_PLAYERS];
new Float:CharacterY[MAX_PLAYERS];
new Float:CharacterZ[MAX_PLAYERS];
new Float:CharacterAngle[MAX_PLAYERS];
new CharacterInterior[MAX_PLAYERS];
new CharacterWorld[MAX_PLAYERS];
new bool:CharacterReady[MAX_PLAYERS];
new bool:CharacterSpawned[MAX_PLAYERS];

new CharacterCreationStep[MAX_PLAYERS];
new CharacterGender[MAX_PLAYERS];

ResetCharacter(playerid)
{
    CharacterID[playerid] = 0;
    CharacterName[playerid][0] = EOS;
    CharacterSkin[playerid] = 0;
    CharacterCash[playerid] = 0;
    CharacterHealth[playerid] = 100.0;
    CharacterArmor[playerid] = 0.0;
    CharacterX[playerid] = CHARACTER_START_X;
    CharacterY[playerid] = CHARACTER_START_Y;
    CharacterZ[playerid] = CHARACTER_START_Z;
    CharacterAngle[playerid] = CHARACTER_START_ANGLE;
    CharacterInterior[playerid] = 0;
    CharacterWorld[playerid] = 0;
    CharacterReady[playerid] = false;
    CharacterSpawned[playerid] = false;
    CharacterCreationStep[playerid] = 0;
    CharacterGender[playerid] = 0;
}
