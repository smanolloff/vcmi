/*
 * unit_melee_dmg_unit.h, part of VCMI engine
 *
 * Authors: listed in file AUTHORS in main folder
 *
 * License: GNU General Public License v2.0 or later
 * Full text of license available in license.txt file, in main folder
 *
 */

#pragma once

#include "AI/MMAI/common.h" // IWYU pragma: keep

#include "BAI/v17/graph/edges/base_v17.h"
#include "BAI/v17/graph/nodes/unit_v17.h"
#include "schema/v17/constants.h"

namespace MMAI::BAI::V17::Graph::Edges
{
namespace S17 = Schema::V17;

namespace detail
{
	using Unit_MeleeDmg_Unit_Traits = S17::EncodingTraits<S17::Graph::EdgeAttributes::Unit_MeleeDmg_Unit>;
	using Unit_MeleeDmg_Unit_Base = Base<Nodes::Unit, Nodes::Unit, Unit_MeleeDmg_Unit_Traits>;
}

class Unit_MeleeDmg_Unit : public detail::Unit_MeleeDmg_Unit_Base
{
public:
	struct Args
	{
		const int vdiffAttacker;
		const int vdiffDefender;
		const int hpdiffAttacker;
		const int hpdiffDefender;
		const int battlefieldValue;
		const int battlefieldHp;
		const bool isIndirect;
	};

	const bool isIndirect;

	static std::shared_ptr<const Unit_MeleeDmg_Unit>
	Create(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Unit> & dstNode, const Args & args)
	{
		return std::make_shared<const Unit_MeleeDmg_Unit>(srcNode, dstNode, args);
	};

	Unit_MeleeDmg_Unit(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Unit> & dstNode, const Args & args);
};
}
