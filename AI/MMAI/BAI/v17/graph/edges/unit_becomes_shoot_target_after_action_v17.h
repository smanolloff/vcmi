/*
 * unit_becomes_shoot_target_after_action.h, part of VCMI engine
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
#include "BAI/v17/graph/nodes/action_v17.h"
#include "BAI/v17/graph/nodes/unit_v17.h"
#include "BAI/v17/graph/util_v17.h"
#include "schema/v17/constants.h"

namespace MMAI::BAI::V17::Graph::Edges
{
namespace S17 = Schema::V17;

namespace detail
{
	using Unit_BecomesShootTargetAfter_Action_Traits = S17::EncodingTraits<S17::Graph::EdgeAttributes::Unit_BecomesShootTargetAfter_Action>;
	using Unit_BecomesShootTargetAfter_Action_Base = Base<Nodes::Unit, Nodes::Action, Unit_BecomesShootTargetAfter_Action_Traits>;
}

class Unit_BecomesShootTargetAfter_Action : public detail::Unit_BecomesShootTargetAfter_Action_Base
{
public:
	static std::shared_ptr<const Unit_BecomesShootTargetAfter_Action>
	Create(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Action> & dstNode, float mult)
	{
		return std::make_shared<const Unit_BecomesShootTargetAfter_Action>(srcNode, dstNode, mult);
	};

	Unit_BecomesShootTargetAfter_Action(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Action> & dstNode, float mult)
		: detail::Unit_BecomesShootTargetAfter_Action_Base(srcNode, dstNode), mult(mult)
	{
		setattr(A::DMG_MULT, permille(mult, 1));
		static_assert(static_cast<size_t>(A::_count) == 1, "whistleblower in case attributes change");
	}

	const float mult;
};
}
