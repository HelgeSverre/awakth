#pragma once

#include <algorithm>
#include <array>
#include <string_view>

namespace awakth {

// Each key remembers the pitch it started, even if Z/X moves the keyboard
// before the key comes up. Zero is unused since the lowest root is C1.
class ComputerKeyboard {
    static constexpr std::string_view layout = "AWSEDFTGYHUJKOLP;";
    std::array<int, layout.size()> pitches{};
    int root = 60;
    bool down = false, up = false;

    bool sounding(int note) const {
        return std::find(pitches.begin(), pitches.end(), note) != pitches.end();
    }

  public:
    // Keep the root on the middle C of the three displayed octaves.
    int firstNote() const { return root - 12; }
    char label(int note) const {
        const int offset = note - root;
        return offset >= 0 && offset < int(layout.size()) ? layout[offset] : 0;
    }

    template <class Send> bool handle(unsigned key, bool press, Send send) {
        if (key >= 'a' && key <= 'z')
            key -= 'a' - 'A';
        if (key == 'Z' || key == 'X') {
            bool &held = key == 'Z' ? down : up;
            if (press && !held)
                root = std::clamp(root + (key == 'Z' ? -12 : 12), 24, 96);
            held = press;
            return true;
        }
        // The same home-row position is Ø on a Norwegian keyboard.
        if (key == 0xf8 || key == 0xd8)
            key = ';';
        if (key > 127)
            return false;
        const auto index = layout.find(static_cast<char>(key));
        if (index == layout.npos)
            return false;
        int &pitch = pitches[index];
        if (press && pitch == 0) {
            const int note = root + int(index);
            if (!sounding(note))
                send(note, 104);
            pitch = note;
        } else if (!press && pitch != 0) {
            const int note = pitch;
            pitch = 0;
            if (!sounding(note))
                send(note, 0);
        }
        return true;
    }

    template <class Send> void releaseAll(Send send) {
        down = up = false;
        for (char key : layout)
            handle(key, false, send);
    }
};
} // namespace awakth
