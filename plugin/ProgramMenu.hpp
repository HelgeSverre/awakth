#pragma once
#include "Programs.hpp"

#include <algorithm>
#include <array>
#include <string_view>
#include <vector>

namespace awakth {
// The program menu lists the programs by category, each under a heading. Hosts
// store program indices, so the menu order is independent of the bank order.
struct ProgramGroup {
    const char *heading;
    std::array<std::string_view, 3> kinds;
    bool column; // The group starts a new menu column.
};
inline constexpr std::array<ProgramGroup, 8> programGroups{{
    {"LEADS", {"Lead", "Hard lead"}, true},
    {"PLUCKS", {"Pluck"}, false},
    {"KEYS / STABS", {"Keys", "Stab"}, false},
    {"PADS", {"Pad"}, true},
    {"ARPS / GATES", {"Arp", "Gate"}, false},
    {"BASSES", {"Bass"}, true},
    {"ARP / GATE BASSES", {"Arp bass", "Gate bass"}, true},
    {"UTILITY / FX", {"Utility", "Dry stack", "FX"}, false},
}};
constexpr float menuItem = 29, menuHeading = 30, menuPadding = 12;

inline int programGroup(const Program &program) {
    for (int g = 0; g < int(programGroups.size()); ++g)
        for (auto kind : programGroups[g].kinds)
            if (!kind.empty() && kind == program.kind)
                return g;
    return -1;
}
// A group with several kinds shows the kind next to each program name.
inline bool showsKind(int group) {
    return !programGroups[group].kinds[1].empty();
}
// A variation follows the program it is named after, for example First Light
// Tight after First Light.
inline int programBase(int i) {
    const std::string_view name = programs[i].name;
    for (int j = 0; j < i; ++j) {
        const std::string_view base = programs[j].name;
        if (name.size() > base.size() && name.substr(0, base.size()) == base &&
            name[base.size()] == ' ')
            return j;
    }
    return i;
}

// One line of the menu: the heading of `group` when `program` is negative.
struct ProgramLine {
    int column, group, program;
};
inline std::vector<ProgramLine> programMenu() {
    std::vector<ProgramLine> lines;
    int column = -1;
    for (int g = 0; g < int(programGroups.size()); ++g) {
        if (programGroups[g].column || column < 0)
            ++column;
        lines.push_back({column, g, -1});
        std::vector<int> members;
        for (int i = 0; i < int(programs.size()); ++i)
            if (programGroup(programs[i]) == g)
                members.push_back(i);
        std::stable_sort(members.begin(), members.end(),
                         [](int a, int b) { return programBase(a) < programBase(b); });
        for (int i : members)
            lines.push_back({column, g, i});
    }
    return lines;
}
inline std::vector<float> programColumnHeights(const std::vector<ProgramLine> &lines) {
    std::vector<float> heights(lines.empty() ? 0 : lines.back().column + 1, menuPadding);
    for (const auto &line : lines)
        heights[line.column] += line.program < 0 ? menuHeading : menuItem;
    return heights;
}
} // namespace awakth
