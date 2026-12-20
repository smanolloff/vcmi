/*
 * hex_stops_unit_v17.h, part of VCMI engine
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
#include "BAI/v17/graph/nodes/hex_v17.h"
#include "BAI/v17/graph/nodes/unit_v17.h"
#include "schema/v17/constants.h"

namespace MMAI::BAI::V17::Graph::Edges
{
namespace detail
{
	using Hex_Stops_Unit_Traits = Schema::V17::EncodingTraits<Schema::V17::Graph::EdgeAttributes::Hex_Stops_Unit>;
	using Hex_Stops_Unit_Base = Base<Nodes::Hex, Nodes::Unit, Hex_Stops_Unit_Traits>;
}

class Hex_Stops_Unit : public detail::Hex_Stops_Unit_Base
{
public:
	static std::shared_ptr<const Hex_Stops_Unit>
	Create(const std::shared_ptr<const Nodes::Hex> & srcNode, const std::shared_ptr<const Nodes::Unit> & dstNode, bool visible)
	{
		return std::make_shared<const Hex_Stops_Unit>(srcNode, dstNode, visible);
	}

	Hex_Stops_Unit(const std::shared_ptr<const Nodes::Hex> & srcNode, const std::shared_ptr<const Nodes::Unit> & dstNode, bool visible)
		: detail::Hex_Stops_Unit_Base(srcNode, dstNode)
	{
		setattr(A::IS_VISIBLE, visible);
		static_assert(static_cast<size_t>(A::_count) == 1, "whistleblower in case attributes change");
	}

	std::string name() const override
	{
		std::stringstream ss;
		ss << detail::Hex_Stops_Unit_Traits::name << "(IS_VISIBLE=" << attr(A::IS_VISIBLE) << ")"
		   << "[" << srcNode->name() << " -> " << dstNode->name() << "]";
		return ss.str();
	}
};
}
