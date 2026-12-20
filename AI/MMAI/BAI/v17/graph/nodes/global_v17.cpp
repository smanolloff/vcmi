/*
 * global.cpp, part of VCMI engine
 *
 * Authors: listed in file AUTHORS in main folder
 *
 * License: GNU General Public License v2.0 or later
 * Full text of license available in license.txt file, in main folder
 *
 */

#include "BAI/v17/graph/nodes/global_v17.h"

#include "BAI/v17/graph/util_v17.h"

#include "battle/BattleSide.h"
#include "schema/v17/types.h"

namespace MMAI::BAI::V17::Graph::Nodes
{

Global::Global(const Args & args)
{
	static_assert(EU(S17::CombatResult::LEFT_WINS) == EU(BattleSide::LEFT_SIDE));
	static_assert(EU(S17::CombatResult::RIGHT_WINS) == EU(BattleSide::RIGHT_SIDE));
	setattr(A::BATTLE_WINNER, EU(args.res));
	setattr(A::BATTLE_ROUND, args.round);
	setattr(A::TOWER_DAMAGE_REL, args.hp > 0 ? permille(args.towerDamage, args.hp) : 0);
	setattr(A::HAS_UPPER_TOWER, args.towers.hasUpperTower);
	setattr(A::HAS_MIDDLE_TOWER, args.towers.hasMiddleTower);
	setattr(A::HAS_BOTTOM_TOWER, args.towers.hasBottomTower);
	setattr(A::HAS_GATE_CORPSE, args.corpses.hasGateCorpse);
	setattr(A::HAS_BRIDGE_CORPSE, args.corpses.hasBridgeCorpse);

	static_assert(EU(A::_count) == 8);
}

}
