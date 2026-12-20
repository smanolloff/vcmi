/*
 * action_ends_at_hex.h, part of VCMI engine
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
#include "BAI/v17/graph/nodes/hex_v17.h"
#include "schema/v17/constants.h"

namespace MMAI::BAI::V17::Graph::Edges
{
namespace S17 = Schema::V17;

namespace detail
{
	using Action_EndsAt_Hex_Traits = S17::EncodingTraits<S17::Graph::EdgeAttributes::Action_EndsAt_Hex>;
	using Action_EndsAt_Hex_Base = Base<Nodes::Action, Nodes::Hex, Action_EndsAt_Hex_Traits>;
}

class Action_EndsAt_Hex : public detail::Action_EndsAt_Hex_Base
{
public:
	static std::shared_ptr<const Action_EndsAt_Hex>
	Create(const std::shared_ptr<const Nodes::Action> & srcNode, const std::shared_ptr<const Nodes::Hex> & dstNode, int isRear)
	{
		return std::make_shared<const Action_EndsAt_Hex>(srcNode, dstNode, isRear);
	};

	Action_EndsAt_Hex(const std::shared_ptr<const Nodes::Action> & srcNode, const std::shared_ptr<const Nodes::Hex> & dstNode, int isRear)
		: detail::Action_EndsAt_Hex_Base(srcNode, dstNode), isRear(isRear)
	{
		setattr(A::IS_REAR, isRear);
		static_assert(static_cast<size_t>(A::_count) == 1, "whistleblower in case attributes change");
	}

	const bool isRear;
};
}
