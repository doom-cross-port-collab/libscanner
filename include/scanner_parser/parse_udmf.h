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

#ifndef __PARSE_UDMF__
#define __PARSE_UDMF__

#include <stddef.h>
#include <stdint.h>

#define BIT(x) (1u << x)

enum UNamespace {
  Unknown,

  Doom,
  Heretic,
  Hexen,
  Strife,

/*
  DelphiDoom,
  DelphiHeretic,
  DelphiHexen,
  DelphiStrife,
  DSDADoom,
  Eternity,
  EDGEClassic,
  Helion,
  Woof,
  ZDoom,

  KillingTime,
*/
};

enum PolyObj {
  Hexen_PO_Anchor = 3000,
  Hexen_PO_Spawn = 3001,
  Hexen_PO_SpawnCrush = 3002,
  Hexen_PO_SpawnHurt = 3003,

  ZDoom_PO_Anchor = 9300,
  ZDoom_PO_Spawn = 9301,
  ZDoom_PO_SpawnCrush = 9302,
  ZDoom_PO_SpawnHurt = 9303,
};

enum LineFlagUniversal {
  ULF_None = 0,
  ULF_Blocking = BIT(0),
  ULF_BlockMonsters = BIT(1),
  ULF_TwoSided = BIT(2),
  ULF_DontPegTop = BIT(3),
  ULF_DontPegBottom = BIT(4),
  ULF_Secret = BIT(5),
  ULF_BlockSound = BIT(6),
  ULF_DontDraw = BIT(7),
  ULF_Mapped = BIT(8),

  ULF_Passuse = BIT(9),

  ULF_JumpOver = BIT(10),
  ULF_BlockFloaters = BIT(11),
  ULF_Translucent = BIT(12),
  ULF_Transparent = BIT(13),
};

enum LineSpacUniversal {
  ULS_None = 0,
  ULS_PlayerCross = BIT(0),
  ULS_PlayerUse = BIT(1),
  ULS_MonsterCross = BIT(2),
  ULS_MonsterUse = BIT(3),
  ULS_Impact = BIT(4),
  ULS_PlayerPush = BIT(5),
  ULS_MonsterPush = BIT(6),
  ULS_MissileCross = BIT(7),
  ULS_RepeatSpecial = BIT(8),
};

enum ThingOptionsUniversal {
  UTF_None = 0,
  UTF_Skill1 = BIT(0),
  UTF_Skill2 = BIT(1),
  UTF_Skill3 = BIT(2),
  UTF_Skill4 = BIT(3),
  UTF_Skill5 = BIT(4),
  UTF_Ambush = BIT(5),
  UTF_Single = BIT(6),
  UTF_DM = BIT(7),
  UTF_Coop = BIT(8),

  UTF_Friend = BIT(9),

  UTF_Dormant = BIT(10),
  UTF_Class1 = BIT(11),
  UTF_Class2 = BIT(12),
  UTF_Class3 = BIT(13),

  UTF_Standing = BIT(14),
  UTF_StrifeAlly = BIT(15),
  UTF_Translucent = BIT(16),
  UTF_Invisible = BIT(17),
};

typedef int16_t DoomEdNum;

typedef struct UMinimalVertex {
  double x;
  double y;
} UMinimalVertex;

typedef struct UMinimalLinedef {
  int32_t id;
  size_t v1_id;
  size_t v2_id;
  int32_t special;
  int32_t args[5];
  int32_t sidefront;
  int32_t sideback;
  uint32_t flags;
  uint32_t spac;
} UMinimalLinedef;

typedef struct UMinimalSidedef {
  size_t sector_id;
  char texturetop[9];
  char texturemiddle[9];
  char texturebottom[9];
  int32_t offsetx;
  int32_t offsety;
} UMinimalSidedef;

typedef struct UMinimalSector {
  int32_t tag;
  int32_t heightfloor;
  int32_t heightceiling;
  char texturefloor[9];
  char textureceiling[9];
  int32_t lightlevel;
  int32_t special;
} UMinimalSector;

typedef struct UMinimalThing {
  int32_t tid;
  DoomEdNum type;
  double x;
  double y;
  double height;
  int32_t angle;
  int32_t special;
  int32_t args[5];
  uint32_t options;
} UMinimalThing;

typedef struct UDMF_LevelData {
  UNamespace u_namespace;

  DoomEdNum po_anchor;
  DoomEdNum po_spawn;
  DoomEdNum po_spawn_crush;
  DoomEdNum po_spawn_hurt;

  const UMinimalVertex *u_minimal_vertex;
  const UMinimalLinedef *u_minimal_linedef;
  const UMinimalSidedef *u_minimal_sidedef;
  const UMinimalSector *u_minimal_sector;
  const UMinimalThing *u_minimal_thing;
} UDMF_LevelData;

#undef BIT

#endif // __PARSE_UDMF__
