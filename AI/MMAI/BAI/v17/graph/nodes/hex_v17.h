/*
 * hex.h, part of VCMI engine
 *
 * Authors: listed in file AUTHORS in main folder
 *
 * License: GNU General Public License v2.0 or later
 * Full text of license available in license.txt file, in main folder
 *
 */

#pragma once

#include "AI/MMAI/common.h" // IWYU pragma: keep

#include "BAI/v17/graph/nodes/base_v17.h"
#include "battle/AccessibilityInfo.h"
#include "battle/BattleHex.h"
#include "battle/CObstacleInstance.h"
#include "schema/v17/constants.h"
#include "schema/v17/graph.h"
#include "schema/v17/types.h"

namespace MMAI::BAI::V17::Graph::Nodes
{
namespace S17 = Schema::V17;

namespace detail
{
	using Hex_Traits = S17::EncodingTraits<S17::Graph::NodeAttributes::Hex>;
	using Hex_Base = Base<Hex_Traits>;
}

class Hex : public detail::Hex_Base
{
public:
	using HexActionHex = std::array<BattleHex, 12>;

	struct extra_index_type
	{
		using result_type = int16_t;
		result_type operator()(const std::shared_ptr<const Hex> & hex) const
		{
			return hex->bhex.toInt();
		}
	};

	struct Args
	{
		const BattleHex & bhex;
		const EAccessibility accessibility;
		const BattleSide side;
		const std::vector<std::shared_ptr<const CObstacleInstance>> & obstacles;
		const S17::WallHP wallHP;
		const bool isGateOpen;
		const bool isSiege;
	};

	static std::shared_ptr<const Hex> Create(const Args & args)
	{
		return std::make_shared<const Hex>(args);
	}

	static int CalcId(const BattleHex & bh);
	static std::pair<int, int> CalcXY(const BattleHex & bh);

	explicit Hex(const Args & args);

	std::string name() const override;

	// Disable guardflags as some of the IS_* attributes may remain unset
	int attr(Attribute a) const;
	void setattr(Attribute a, int value);

	const BattleHex bhex;
	const int id;

private:
	void setStateMask(EAccessibility accessibility, const std::vector<std::shared_ptr<const CObstacleInstance>> & obstacles, BattleSide side, bool isGateOpen);

	void setMoatFlags(const CObstacleInstance * obstacle, bool isGateOpen, BattleSide side);
};

}
