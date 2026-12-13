#pragma once
#include <cstddef>
#include "archangel.h"
#include "archon.h"
#include "valkyrie.h"
#include "firestorm.h"
#include "atlantis.h"
#include "crystal_blade.h"
#include "excalibur.h"
#include "kraken.h"
#include "mechatronic.h"
#include "phoenix.h"

struct LegendaryCueAsset { const unsigned char* bytes; std::size_t size; const char* name; };
static const LegendaryCueAsset kLegendaryCueAssets[] = {
    {cue_archangel_png, cue_archangel_png_size, "ARCHANGEL"},
    {cue_archon_png, cue_archon_png_size, "ARCHON"},
    {cue_valkyrie_png, cue_valkyrie_png_size, "VALKYRIE"},
    {cue_firestorm_png, cue_firestorm_png_size, "FIRESTORM"},
    {cue_atlantis_png, cue_atlantis_png_size, "ATLANTIS"},
    {cue_crystal_blade_png, cue_crystal_blade_png_size, "CRYSTAL BLADE"},
    {cue_excalibur_png, cue_excalibur_png_size, "EXCALIBUR"},
    {cue_kraken_png, cue_kraken_png_size, "KRAKEN"},
    {cue_mechatronic_png, cue_mechatronic_png_size, "MECHATRONIC"},
    {cue_phoenix_png, cue_phoenix_png_size, "PHOENIX"},
};
static constexpr int kLegendaryCueAssetCount = sizeof(kLegendaryCueAssets) / sizeof(kLegendaryCueAssets[0]);
