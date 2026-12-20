/*
 * supplementary_data.cpp, part of VCMI engine
 *
 * Authors: listed in file AUTHORS in main folder
 *
 * License: GNU General Public License v2.0 or later
 * Full text of license available in license.txt file, in main folder
 *
 */

#include "BAI/v17/supplementary_data_v17.h"

#include "schema/v17/types.h"

namespace MMAI::BAI::V17
{

Schema::V17::AttackLogs SupplementaryData::getAttackLogs() const
{
	auto res = Schema::V17::AttackLogs{};
	res.reserve(attackLogs.size());

	for(const auto & al : attackLogs)
		res.push_back(&al);

	return res;
}

}
