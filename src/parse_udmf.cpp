/*
** Copyright (c) 2026, Braden "Blzut3" Obrzut
** All rights reserved.
**
** Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are met:
**     * Redistributions of source code must retain the above copyright
**       notice, this list of conditions and the following disclaimer.
**     * Redistributions in binary form must reproduce the above copyright
**       notice, this list of conditions and the following disclaimer in the
**       documentation and/or other materials provided with the distribution.
**     * The names of its contributors may be used to endorse or promote
**       products derived from this software without specific prior written
**       permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
** AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
** IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
** ARE DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDER BE LIABLE FOR ANY DIRECT,
** INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
** (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
** LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
** ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
** THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

// HEADER FILES ------------------------------------------------------------

#include <algorithm>
#include <string.h>
#include <vector>

#include "scanner/scanner.h"
#include "scanner_parser/parse_udmf.h"

// MACROS ------------------------------------------------------------------

// TYPES -------------------------------------------------------------------

struct UDMF_LocalLevelData
{
  std::vector<UMinimalVertex> u_minimal_vertex;
  std::vector<UMinimalLinedef> u_minimal_linedef;
  std::vector<UMinimalSidedef> u_minimal_sidedef;
  std::vector<UMinimalSector> u_minimal_sector;
  std::vector<UMinimalThing> u_minimal_thing;
};

// EXTERNAL FUNCTION PROTOTYPES --------------------------------------------

// PUBLIC FUNCTION PROTOTYPES ----------------------------------------------

// PRIVATE FUNCTION PROTOTYPES ---------------------------------------------

// EXTERNAL DATA DECLARATIONS ----------------------------------------------

// PUBLIC DATA DEFINITIONS -------------------------------------------------

// PRIVATE DATA DEFINITIONS ------------------------------------------------

static UDMF_LocalLevelData local_level;

// CODE --------------------------------------------------------------------

//==========================================================================
//
//
//
//==========================================================================

inline static void StringToLower(std::string &str)
{
  std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
}

//==========================================================================
//
//
//
//==========================================================================

template <typename T, size_t TSize = sizeof(T)>
constexpr void UtilZero(T *data)
{
  memset(data, 0, TSize);
}

//==========================================================================
//
//
//
//==========================================================================

inline static void CopyLumpCString(char *dest, const char *src)
{
  for (size_t index = 0; index < 8; index++)
  {
    dest[index] = src[index];
    if (src[index] == '\0') break;
  }
}

//==========================================================================
//
//
//
//==========================================================================

inline static int32_t UScanInt(Scanner &s)
{
  int32_t x = 0;
  s.MustGetToken('=');

  bool neg = s.CheckToken('-');
  s.MustGetToken(TK_IntConst);
  x = neg ? -s->number : s->number;

  s.MustGetToken(';');
  return x;
}

//==========================================================================
//
//
//
//==========================================================================

inline static double UScanFloat(Scanner &s)
{
  double x = 0;
  s.MustGetToken('=');

  bool neg = s.CheckToken('-');
  s.MustGetToken(TK_FloatConst);
  x = neg ? -s->decimal : s->decimal;

  s.MustGetToken(';');
  return x;
}

//==========================================================================
//
//
//
//==========================================================================

inline static uint32_t UScanFlag(Scanner &s, uint32_t f)
{
  uint32_t x = 0;
  s.MustGetToken('=');

  s.MustGetToken(TK_BoolConst);
  if (s->boolean) x |= f;

  s.MustGetToken(';');
  return x;
}

//==========================================================================
//
//
//
//==========================================================================

inline static void UScanLumpName(Scanner &s, char *x)
{
  s.MustGetToken('=');
  s.MustGetToken(TK_StringConst);
  CopyLumpCString(x, s->str.data());
  s.MustGetToken(';');
}

//==========================================================================
//
//
//
//==========================================================================

static inline void UScanSkip(Scanner &s)
{
  if (s.CheckToken('='))
  {
    while (s.TokensLeft())
    {
      if (s.CheckToken(';'))
      {
        break;
      }

      s.GetNextToken(true);
    }
    return;
  }

  s.MustGetToken('{');
  int brace_count = 1;
  while (s.TokensLeft())
  {
    if (s.CheckToken('}'))
    {
      --brace_count;
    }
    else if (s.CheckToken('{'))
    {
      ++brace_count;
    }
    if (!brace_count)
    {
      break;
    }
    s.GetNextToken(true);
  }
}

//==========================================================================
//
//
//
//==========================================================================

static void ParseUNamespace(Scanner &s, UDMF_LevelData *level)
{
  s.MustGetToken('=');
  s.MustGetToken(TK_StringConst);
  std::string key = SCString_GetChars(s->str);
  StringToLower(key);
  auto prop = key.c_str();
  s.MustGetToken(';');

  UNamespace u_namespace = UNamespace::Unknown;

  if (!strcmp(prop, "doom"))
  {
    u_namespace = UNamespace::Doom;
  }
  else if (!strcmp(prop, "heretic"))
  {
    u_namespace = UNamespace::Heretic;
  }
  else if (!strcmp(prop, "hexen"))
  {
    u_namespace = UNamespace::Hexen;
  }
  else if (!strcmp(prop, "strife"))
  {
    u_namespace = UNamespace::Strife;
  }
/*
  else if (!strcmp(prop, "delphidoom"))
  {
    u_namespace = UNamespace::DelphiDoom;
  }
  else if (!strcmp(prop, "delphiheretic"))
  {
    u_namespace = UNamespace::DelphiHeretic;
  }
  else if (!strcmp(prop, "delphihexen"))
  {
    u_namespace = UNamespace::DelphiHexen;
  }
  else if (!strcmp(prop, "delphistrife"))
  {
    u_namespace = UNamespace::DelphiStrife;
  }
  else if (!strcmp(prop, "dsda"))
  {
    u_namespace = UNamespace::DSDADoom;
  }
  else if (!strcmp(prop, "eternity"))
  {
    u_namespace = UNamespace::Eternity;
  }
  else if (!strcmp(prop, "edge-classic"))
  {
    u_namespace = UNamespace::EDGEClassic;
  }
  else if (!strcmp(prop, "helion"))
  {
    u_namespace = UNamespace::Helion;
  }
  else if (!strcmp(prop, "woof"))
  {
    u_namespace = UNamespace::Woof;
  }
  else if (!strcmp(prop, "zdoom"))
  {
    u_namespace = UNamespace::ZDoom;
  }
  else if (!strcmp(prop, "killingtime"))
  {
    u_namespace = UNamespace::KillingTime;
  }
*/

  level->u_namespace = u_namespace;

  switch (level->u_namespace)
  {
  case UNamespace::Hexen:
  // case UNamespace::DelphiHexen:
    level->po_anchor = Hexen_PO_Anchor;
    level->po_spawn = Hexen_PO_Spawn;
    level->po_spawn_crush = Hexen_PO_SpawnCrush;
    level->po_spawn_hurt = Hexen_PO_SpawnHurt;
    break;
  default:
    level->po_anchor = ZDoom_PO_Anchor;
    level->po_spawn = ZDoom_PO_Spawn;
    level->po_spawn_crush = ZDoom_PO_SpawnCrush;
    level->po_spawn_hurt = ZDoom_PO_SpawnHurt;
    break;
  }
}

//==========================================================================
//
//
//
//==========================================================================

static void ParseUVertex(Scanner &s, UDMF_LocalLevelData *level)
{
  UMinimalVertex vertex;
  UtilZero(&vertex);

  s.MustGetToken('{');
  while (!s.CheckToken('}'))
  {
    s.MustGetToken(TK_Identifier);
    std::string key = SCString_GetChars(s->str);
    StringToLower(key);
    auto prop = key.c_str();

    if (!strcmp(prop, "x"))
    {
      vertex.x = UScanFloat(s);
    }
    else if (!strcmp(prop, "y"))
    {
      vertex.y = UScanFloat(s);
    }
    else
    {
      UScanSkip(s);
    }
  }

  level->u_minimal_vertex.push_back(vertex);
}

//==========================================================================
//
//
//
//==========================================================================

static void ParseULinedef(Scanner &s, UDMF_LocalLevelData *level)
{
  UMinimalLinedef linedef;
  UtilZero(&linedef);
  linedef.sideback = -1;

  s.MustGetToken('{');
  while (!s.CheckToken('}'))
  {
    s.MustGetToken(TK_Identifier);
    std::string key = SCString_GetChars(s->str);
    StringToLower(key);
    auto prop = key.c_str();

    if (!strcmp(prop, "v1"))
    {
      linedef.v1_id = static_cast<size_t>(UScanInt(s));
    }
    else if (!strcmp(prop, "v2"))
    {
      linedef.v2_id = static_cast<size_t>(UScanInt(s));
    }
    else if (!strcmp(prop, "special"))
    {
      linedef.special = UScanInt(s);
    }
    else if (!strcmp(prop, "id"))
    {
      linedef.id = UScanInt(s);
    }
    else if (!strcmp(prop, "arg0"))
    {
      linedef.args[0] = UScanInt(s);
    }
    else if (!strcmp(prop, "arg1"))
    {
      linedef.args[1] = UScanInt(s);
    }
    else if (!strcmp(prop, "arg2"))
    {
      linedef.args[2] = UScanInt(s);
    }
    else if (!strcmp(prop, "arg3"))
    {
      linedef.args[3] = UScanInt(s);
    }
    else if (!strcmp(prop, "arg4"))
    {
      linedef.args[4] = UScanInt(s);
    }
    else if (!strcmp(prop, "sidefront"))
    {
      linedef.sidefront = UScanInt(s);
    }
    else if (!strcmp(prop, "sideback"))
    {
      linedef.sideback = UScanInt(s);
    }
    else if (!strcmp(prop, "blocking"))
    {
      linedef.flags |= UScanFlag(s, ULF_Blocking);
    }
    else if (!strcmp(prop, "blockmonsters"))
    {
      linedef.flags |= UScanFlag(s, ULF_BlockMonsters);
    }
    else if (!strcmp(prop, "twosided"))
    {
      linedef.flags |= UScanFlag(s, ULF_TwoSided);
    }
    else if (!strcmp(prop, "dontpegtop"))
    {
      linedef.flags |= UScanFlag(s, ULF_DontPegTop);
    }
    else if (!strcmp(prop, "dontpegbottom"))
    {
      linedef.flags |= UScanFlag(s, ULF_DontPegBottom);
    }
    else if (!strcmp(prop, "secret"))
    {
      linedef.flags |= UScanFlag(s, ULF_Secret);
    }
    else if (!strcmp(prop, "blocksound"))
    {
      linedef.flags |= UScanFlag(s, ULF_BlockSound);
    }
    else if (!strcmp(prop, "dontdraw"))
    {
      linedef.flags |= UScanFlag(s, ULF_DontDraw);
    }
    else if (!strcmp(prop, "mapped"))
    {
      linedef.flags |= UScanFlag(s, ULF_Mapped);
    }
    else if (!strcmp(prop, "jumpover"))
    {
      linedef.flags |= UScanFlag(s, ULF_JumpOver);
    }
    else if (!strcmp(prop, "blockfloaters"))
    {
      linedef.flags |= UScanFlag(s, ULF_BlockFloaters);
    }
    else if (!strcmp(prop, "translucent"))
    {
      linedef.flags |= UScanFlag(s, ULF_Translucent);
    }
    else if (!strcmp(prop, "transparent"))
    {
      linedef.flags |= UScanFlag(s, ULF_Transparent);
    }
    else if (!strcmp(prop, "playercross"))
    {
      linedef.spac |= UScanFlag(s, ULS_PlayerCross);
    }
    else if (!strcmp(prop, "playeruse"))
    {
      linedef.spac |= UScanFlag(s, ULS_PlayerUse);
    }
    else if (!strcmp(prop, "monstercross"))
    {
      linedef.spac |= UScanFlag(s, ULS_MonsterCross);
    }
    else if (!strcmp(prop, "monsteruse"))
    {
      linedef.spac |= UScanFlag(s, ULS_MonsterUse);
    }
    else if (!strcmp(prop, "impact"))
    {
      linedef.spac |= UScanFlag(s, ULS_Impact);
    }
    else if (!strcmp(prop, "playerpush"))
    {
      linedef.spac |= UScanFlag(s, ULS_PlayerPush);
    }
    else if (!strcmp(prop, "monsterpush"))
    {
      linedef.spac |= UScanFlag(s, ULS_MonsterPush);
    }
    else if (!strcmp(prop, "missilecross"))
    {
      linedef.spac |= UScanFlag(s, ULS_MissileCross);
    }
    else if (!strcmp(prop, "repeatspecial"))
    {
      linedef.spac |= UScanFlag(s, ULS_RepeatSpecial);
    }
    else
    {
      UScanSkip(s);
    }
  }

  level->u_minimal_linedef.push_back(linedef);
}

//==========================================================================
//
//
//
//==========================================================================

static void ParseUSidedef(Scanner &s, UDMF_LocalLevelData *level)
{
  UMinimalSidedef sidedef;
  UtilZero(&sidedef);
  sidedef.texturebottom[0] = '-';
  sidedef.texturemiddle[0] = '-';
  sidedef.texturetop[0] = '-';

  s.MustGetToken('{');
  while (!s.CheckToken('}'))
  {
    s.MustGetToken(TK_Identifier);
    std::string key = SCString_GetChars(s->str);
    StringToLower(key);
    auto prop = key.c_str();

    if (!strcmp(prop, "offsetx"))
    {
      sidedef.offsetx = UScanInt(s);
    }
    else if (!strcmp(prop, "offsety"))
    {
      sidedef.offsety = UScanInt(s);
    }
    else if (!strcmp(prop, "sector"))
    {
      sidedef.sector_id = static_cast<size_t>(UScanInt(s));
    }
    else if (!strcmp(prop, "texturetop"))
    {
      UScanLumpName(s, sidedef.texturetop);
    }
    else if (!strcmp(prop, "texturemiddle"))
    {
      UScanLumpName(s, sidedef.texturemiddle);
    }
    else if (!strcmp(prop, "texturebottom"))
    {
      UScanLumpName(s, sidedef.texturebottom);
    }
    else
    {
      UScanSkip(s);
    }
  }

  level->u_minimal_sidedef.push_back(sidedef);
}

//==========================================================================
//
//
//
//==========================================================================

static void ParseUSector(Scanner &s, UDMF_LocalLevelData *level)
{
  UMinimalSector sector;
  UtilZero(&sector);
  sector.lightlevel = 160;
  sector.texturefloor[0] = '-';
  sector.textureceiling[0] = '-';

  s.MustGetToken('{');
  while (!s.CheckToken('}'))
  {
    s.MustGetToken(TK_Identifier);
    std::string key = SCString_GetChars(s->str);
    StringToLower(key);
    auto prop = key.c_str();

    if (!strcmp(prop, "heightfloor"))
    {
      sector.heightfloor = UScanInt(s);
    }
    else if (!strcmp(prop, "heightceiling"))
    {
      sector.heightceiling = UScanInt(s);
    }
    else if (!strcmp(prop, "texturefloor"))
    {
      UScanLumpName(s, sector.texturefloor);
    }
    else if (!strcmp(prop, "textureceiling"))
    {
      UScanLumpName(s, sector.textureceiling);
    }
    else if (!strcmp(prop, "lightlevel"))
    {
      sector.lightlevel = UScanInt(s);
    }
    else if (!strcmp(prop, "special"))
    {
      sector.special = UScanInt(s);
    }
    else if (!strcmp(prop, "id"))
    {
      sector.tag = UScanInt(s);
    }
    else
    {
      UScanSkip(s);
    }
  }

  level->u_minimal_sector.push_back(sector);
}

//==========================================================================
//
//
//
//==========================================================================

static void ParseUThing(Scanner &s, UDMF_LocalLevelData *level)
{
  UMinimalThing thing;
  UtilZero(&thing);

  s.MustGetToken('{');
  while (!s.CheckToken('}'))
  {
    s.MustGetToken(TK_Identifier);
    std::string key = SCString_GetChars(s->str);
    StringToLower(key);
    auto prop = key.c_str();

    if (!strcmp(prop, "type"))
    {
      thing.type = UScanInt(s);
    }
    else if (!strcmp(prop, "id"))
    {
      thing.tid = UScanInt(s);
    }
    else if (!strcmp(prop, "x"))
    {
      thing.x = UScanFloat(s);
    }
    else if (!strcmp(prop, "y"))
    {
      thing.y = UScanFloat(s);
    }
    else if (!strcmp(prop, "height"))
    {
      thing.height = UScanFloat(s);
    }
    else if (!strcmp(prop, "angle"))
    {
      thing.angle = UScanInt(s);
    }
    else if (!strcmp(prop, "skill1"))
    {
      thing.options |= UScanFlag(s, UTF_Skill1);
    }
    else if (!strcmp(prop, "skill2"))
    {
      thing.options |= UScanFlag(s, UTF_Skill2);
    }
    else if (!strcmp(prop, "skill3"))
    {
      thing.options |= UScanFlag(s, UTF_Skill3);
    }
    else if (!strcmp(prop, "skill4"))
    {
      thing.options |= UScanFlag(s, UTF_Skill4);
    }
    else if (!strcmp(prop, "skill5"))
    {
      thing.options |= UScanFlag(s, UTF_Skill5);
    }
    else if (!strcmp(prop, "ambush"))
    {
      thing.options |= UScanFlag(s, UTF_Ambush);
    }
    else if (!strcmp(prop, "single"))
    {
      thing.options |= UScanFlag(s, UTF_Single);
    }
    else if (!strcmp(prop, "dm"))
    {
      thing.options |= UScanFlag(s, UTF_DM);
    }
    else if (!strcmp(prop, "coop"))
    {
      thing.options |= UScanFlag(s, UTF_Coop);
    }
    else if (!strcmp(prop, "friend"))
    {
      thing.options |= UScanFlag(s, UTF_Friend);
    }
    else if (!strcmp(prop, "dormant"))
    {
      thing.options |= UScanFlag(s, UTF_Dormant);
    }
    else if (!strcmp(prop, "class1"))
    {
      thing.options |= UScanFlag(s, UTF_Class1);
    }
    else if (!strcmp(prop, "class2"))
    {
      thing.options |= UScanFlag(s, UTF_Class2);
    }
    else if (!strcmp(prop, "class3"))
    {
      thing.options |= UScanFlag(s, UTF_Class3);
    }
    else if (!strcmp(prop, "standing"))
    {
      thing.options |= UScanFlag(s, UTF_Standing);
    }
    else if (!strcmp(prop, "strifeally"))
    {
      thing.options |= UScanFlag(s, UTF_StrifeAlly);
    }
    else if (!strcmp(prop, "translucent"))
    {
      thing.options |= UScanFlag(s, UTF_Translucent);
    }
    else if (!strcmp(prop, "invisible"))
    {
      thing.options |= UScanFlag(s, UTF_Invisible);
    }
    else
    {
      UScanSkip(s);
    }
  }

  level->u_minimal_thing.push_back(thing);
}

//==========================================================================
//
//
//
//==========================================================================

void ClearDataUDMF()
{
  local_level.u_minimal_vertex.clear();
  local_level.u_minimal_linedef.clear();
  local_level.u_minimal_sidedef.clear();
  local_level.u_minimal_sector.clear();
  local_level.u_minimal_thing.clear();
}

//==========================================================================
//
//
//
//==========================================================================

bool ParseTextMap(UDMF_LevelData *level, const char* mapname, const char *data, const uint32_t size)
{
  bool error = false;
  auto s = Scanner(data, size);
  ClearDataUDMF();

  while (s.TokensLeft())
  {
    s.MustGetToken(TK_Identifier);
    std::string toplevel = SCString_GetChars(s->str);
    StringToLower(toplevel);
    auto prop = toplevel.c_str();

    if (!strcmp(prop, "namespace"))
    {
      ParseUNamespace(s, level);
    }
    else if (!strcmp(prop, "vertex"))
    {
      ParseUVertex(s, &local_level);
    }
    else if (!strcmp(prop, "linedef"))
    {
      ParseULinedef(s, &local_level);
    }
    else if (!strcmp(prop, "sidedef"))
    {
      ParseUSidedef(s, &local_level);
    }
    else if (!strcmp(prop, "sector"))
    {
      ParseUSector(s, &local_level);
    }
    else if (!strcmp(prop, "thing"))
    {
      ParseUThing(s, &local_level);
    }
    else
    {
      UScanSkip(s);
    }
  }

  if (local_level.u_minimal_vertex.empty())
  {
    error = true;
    s.ScriptMessage(Scanner::ERROR, "Not enough UDMF vertices for map %s. Check your TEXTMAP.", mapname);
  }

  if (local_level.u_minimal_linedef.empty())
  {
    error = true;
    s.ScriptMessage(Scanner::ERROR, "Not enough UDMF linedefs for map %s. Check your TEXTMAP.", mapname);
  }

  if (local_level.u_minimal_sidedef.empty())
  {
    error = true;
    s.ScriptMessage(Scanner::ERROR, "Not enough UDMF sidedefs for map %s. Check your TEXTMAP.", mapname);
  }

  if (local_level.u_minimal_sector.empty())
  {
    error = true;
    s.ScriptMessage(Scanner::ERROR, "Not enough UDMF sectors for map %s. Check your TEXTMAP.", mapname);
  }

  if (local_level.u_minimal_thing.empty())
  {
    error = true;
    s.ScriptMessage(Scanner::ERROR, "Not enough UDMF things for map %s. Check your TEXTMAP.", mapname);
  }

  level->u_minimal_vertex = local_level.u_minimal_vertex.data();
  level->u_minimal_linedef = local_level.u_minimal_linedef.data();
  level->u_minimal_sidedef = local_level.u_minimal_sidedef.data();
  level->u_minimal_sector = local_level.u_minimal_sector.data();
  level->u_minimal_thing = local_level.u_minimal_thing.data();

  return error;
}
