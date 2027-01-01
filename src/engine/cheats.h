// Optional cheats (the Cheats tab). Each is a CPU hook at a known code address in the US
// ROM that adjusts registers as the game's own routine runs; nothing in the ROM is changed.
//
// That matters for the game's copy protection, which must never see a difference:
//   - C0A11C..C0A14F looks for a copier (save RAM that is too big) and a wrong region;
//   - C1FFD3 sums those bytes into 7E:B539. Not 0 = tampered with, and the enemy spawner then
//     skips its chance roll (C0281A): enemies everywhere;
//   - C3FDC4 sums them again late in the game, and on a mismatch erases the saves and hangs.
// So: no cheat may patch ROM bytes, write 7E:B539, or change the save RAM's size.
#pragma once
#include <cstdint>
#include <string>

namespace ebt {

struct CheatFlags {
  bool jeffFixes = false;    // Jeff repairs a broken item every night (his IQ still has to be enough)
  bool alwaysDrops = false;  // enemies always leave the item they carry (rare gear included)
  bool waterWalk = false;    // wading through water at the normal walking speed
  bool toolbox = false;      // broken items go to a toolbox (Escargo Express storage), not Goods
  bool maxDamage = false;    // every hit the party lands takes 9999 HP (Giygas excepted)
  int encounterPct = 100;    // chance of enemies appearing on the map, percent of the game's (0 = none)
  int expPct = 100;          // exp won in battle, percent of the game's
  bool any() const { return jeffFixes || alwaysDrops || waterWalk || toolbox || maxDamage || encounterPct != 100 || expPct != 100; }
};

extern CheatFlags gCheats;
extern bool gCheatsOn;   // any() cached for the per-instruction hook

void setCheats(const CheatFlags& f);
void cheatsExecSlow(void* mem, uint32_t pc);
inline void cheatsExec(void* mem, uint32_t pc) { if (gCheatsOn) cheatsExecSlow(mem, pc); }

// A repair the toolbox made: the broken item, what it became, and where it went
// (a character id whose Goods took it, or 0 = no room anywhere, it stays in the toolbox).
struct ToolboxRepair { int from = 0, to = 0, wentTo = 0; };
bool takeToolboxRepair(ToolboxRepair& r);   // false when there is none new

// The toolbox is the game's Escargo Express storage list: 36 item ids at 7E:984B, packed,
// 0 after the last. It is part of the save, so nothing is lost when the cheat is off.
enum : uint32_t { kStorageList = 0x984B, kStorageSize = 36 };

}  // namespace ebt
