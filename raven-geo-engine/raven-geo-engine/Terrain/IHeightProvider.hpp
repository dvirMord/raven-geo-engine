#pragma once
#include <optional>
#include "../Models/TerrainCell.hpp"
#include "../Models/TerrainBlock.hpp"
using Models::TerrainCell;
using Models::TerrainBlock;
using std::optional;

namespace Terrain
{
	class IHeightProvider
	{
	public:
		virtual ~IHeightProvider() = default;
		virtual optional<TerrainCell> getCellAt(const double latitude, const double longitude) const = 0;
		virtual optional<TerrainBlock> getBlockAt(const double latitude, const double longitude) const = 0;
	};
}	