#pragma once
// ========================================================
// DemoResult - data produced by buildDemos(), consumed by the GUI.
// Each demo populates whichever fields are relevant; the renderer
// picks the right visualization based on which fields are non-empty.
// ========================================================
#include <string>
#include <utility>
#include <vector>

struct DemoResult {
	std::string title;

	// Text panel (left column)
	std::vector<std::string> lines;

	// Bar chart - pairs of (label, value)
	std::vector<std::pair<std::string, double>> bars;

	// Simple integer array visualized as a bar chart
	std::vector<int> arr;

	// Scatter plot - (x, y) in [-1,1], paired with inside/outside flag
	std::vector<std::pair<double, double>> pts;
	std::vector<bool>		       ptsIn;

	// 2D random-walk path (integer lattice)
	std::vector<std::pair<int, int>> walk;

	// Skip-list lanes: (key, max_level) for each node in key order
	std::vector<std::pair<int, int>> skipLanes;

	// Bit-array visualization (e.g. Bloom filter)
	std::vector<bool> bits;

	// Heat-map grid (e.g. Count-Min Sketch table)
	std::vector<std::vector<int>> grid;
	std::string                   gridLabel;
};
