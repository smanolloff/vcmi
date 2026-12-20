/*
 * unit_is_stopped_by_hex_v17.h, part of VCMI engine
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
	using Unit_IsStoppedBy_Hex_Traits = Schema::V17::EncodingTraits<Schema::V17::Graph::EdgeAttributes::Unit_IsStoppedBy_Hex>;
	using Unit_IsStoppedBy_Hex_Base = Base<Nodes::Unit, Nodes::Hex, Unit_IsStoppedBy_Hex_Traits>;
}

class Unit_IsStoppedBy_Hex : public detail::Unit_IsStoppedBy_Hex_Base
{
public:
	static std::shared_ptr<const Unit_IsStoppedBy_Hex>
	Create(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Hex> & dstNode, bool visible)
	{
		return std::make_shared<const Unit_IsStoppedBy_Hex>(srcNode, dstNode, visible);
	}

	Unit_IsStoppedBy_Hex(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Hex> & dstNode, bool visible)
		: detail::Unit_IsStoppedBy_Hex_Base(srcNode, dstNode)
	{
		setattr(A::IS_VISIBLE, visible);
		static_assert(static_cast<size_t>(A::_count) == 1, "whistleblower in case attributes change");
	}

	std::string name() const override
	{
		return detail::Unit_IsStoppedBy_Hex_Base::name() + "(IS_VISIBLE=" + std::to_string(attr(A::IS_VISIBLE)) + ")";
	}
};
}
