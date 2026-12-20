/*
 * unit_is_damaged_by_hex_v17.h, part of VCMI engine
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
#include "BAI/v17/graph/util_v17.h"
#include "schema/v17/constants.h"

namespace MMAI::BAI::V17::Graph::Edges
{
namespace detail
{
	using Unit_IsDamagedBy_Hex_Traits = Schema::V17::EncodingTraits<Schema::V17::Graph::EdgeAttributes::Unit_IsDamagedBy_Hex>;
	using Unit_IsDamagedBy_Hex_Base = Base<Nodes::Unit, Nodes::Hex, Unit_IsDamagedBy_Hex_Traits>;
}

class Unit_IsDamagedBy_Hex : public detail::Unit_IsDamagedBy_Hex_Base
{
public:
	static std::shared_ptr<const Unit_IsDamagedBy_Hex>
	Create(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Hex> & dstNode, double dmgRel, bool visible)
	{
		return std::make_shared<const Unit_IsDamagedBy_Hex>(srcNode, dstNode, dmgRel, visible);
	}

	Unit_IsDamagedBy_Hex(const std::shared_ptr<const Nodes::Unit> & srcNode, const std::shared_ptr<const Nodes::Hex> & dstNode, double dmgRel, bool visible)
		: detail::Unit_IsDamagedBy_Hex_Base(srcNode, dstNode)
	{
		setattr(A::DMG_REL, permille(dmgRel, 1));
		setattr(A::IS_VISIBLE, visible);
		static_assert(static_cast<size_t>(A::_count) == 2, "whistleblower in case attributes change");
	}

	std::string name() const override
	{
		return detail::Unit_IsDamagedBy_Hex_Base::name() + "(DMG_REL=" + std::to_string(attr(A::DMG_REL))
			+ ", IS_VISIBLE=" + std::to_string(attr(A::IS_VISIBLE)) + ")";
	}
};
}
