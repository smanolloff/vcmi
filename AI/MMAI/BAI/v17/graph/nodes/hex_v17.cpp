/*
 * hex.cpp, part of VCMI engine
 *
 * Authors: listed in file AUTHORS in main folder
 *
 * License: GNU General Public License v2.0 or later
 * Full text of license available in license.txt file, in main folder
 *
 */

#include "BAI/v17/graph/nodes/hex_v17.h"

#include "AI/MMAI/common.h"


namespace MMAI::BAI::V17::Graph::Nodes
{

int Hex::CalcId(const BattleHex & bh)
{
	ASSERT(bh.isAvailable(), "Hex unavailable: " + std::to_string(bh.toInt()));
	return bh.getX() - 1 + (bh.getY() * 15);
}

std::pair<int, int> Hex::CalcXY(const BattleHex & bh)
{
	return {bh.getX() - 1, bh.getY()};
}

Hex::Hex(const Args & args) : bhex(args.bhex), id(CalcId(args.bhex))
{
	auto [x, y] = CalcXY(bhex);

	guardflags.set(); // See note for attr()/setattr() in Hex.h


	setattr(A::Y_COORD, y);
	setattr(A::X_COORD, x);
	setattr(A::WALL_HEALTH, EU(args.wallHP));

	if(!args.isSiege)
	{
		setattr(A::IS_SIEGE_GATE, 0);
		setattr(A::IS_SIEGE_BRIDGE, 0);
	}
	else if(bhex == BattleHex::GATE_INNER || bhex == BattleHex::GATE_OUTER)
		setattr(A::IS_SIEGE_GATE, 1);
	else if(bhex == BattleHex::GATE_BRIDGE)
		setattr(A::IS_SIEGE_BRIDGE, 1);

	switch(args.accessibility)
	{
		case EAccessibility::ACCESSIBLE:
			setattr(A::IS_PASSABLE, 1);
			break;
		case EAccessibility::OBSTACLE:
		case EAccessibility::UNAVAILABLE:
			setattr(A::IS_OBSTACLE, 1);
			break;
		case EAccessibility::GATE:
			setattr(A::IS_PASSABLE, args.side == BattleSide::DEFENDER);
			break;
		case EAccessibility::ALIVE_STACK:
		case EAccessibility::DESTRUCTIBLE_WALL:
			break; // nothing to set
		default:
			THROW_FORMAT("Unexpected hex accessibility for bhex %d: %d", bhex.toInt() % EU(args.accessibility));
	}
}

std::string Hex::name() const
{
	std::stringstream ss;
	ss << detail::Hex_Base::name() << "(y=" << attr(A::Y_COORD) << ",x=" << attr(A::X_COORD) << ")";
	return ss.str();
}


int Hex::attr(Attribute a) const
{
	return attrs.at(EU(a));
}

void Hex::setattr(Attribute a, int value)
{
	attrs.at(EU(a)) = value;
}

}
