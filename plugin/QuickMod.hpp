#pragma once
#include "Matrix.hpp"

namespace awakth {

// Map a panel parameter ID to its corresponding modulation matrix target, or -1.
inline int modTargetForParameter(int id) {
    if (id < osc(4)) {
        const int n = id / OscSize, f = id % OscSize;
        switch (f) {
        case Fine:
            return mod::oscBase(n) + mod::OscFine;
        case Gain:
            return mod::oscBase(n) + mod::OscLevel;
        case Pan:
            return mod::oscBase(n) + mod::OscPan;
        case Detune:
            return mod::oscBase(n) + mod::OscDetune;
        case Blend:
            return mod::oscBase(n) + mod::OscBlend;
        case Width:
            return mod::oscBase(n) + mod::OscWidth;
        default:
            return -1;
        }
    }
    if (id < layer(2)) {
        const int n = (id - layer(0)) / LayerSize, f = (id - layer(0)) % LayerSize;
        const int base = mod::layerBase(n);
        switch (f) {
        case Cutoff:
            return base + mod::Cutoff;
        case Resonance:
            return base + mod::Resonance;
        case Drive:
            return base + mod::Drive;
        case Env:
            return base + mod::EnvAmount;
        case Track:
            return base + mod::KeyTrack;
        case Attack:
        case Decay:
        case Sustain:
        case Release:
        case FAttack:
        case FDecay:
        case FSustain:
        case FRelease:
            return base + mod::AmpAttack + (f - Attack);
        default:
            return -1;
        }
    }
    if (id == lfo(0) + 1)
        return mod::Rate1;
    if (id == lfo(0) + 2)
        return mod::Depth1;
    if (id == lfo(1) + 1)
        return mod::Rate2;
    if (id == lfo(1) + 2)
        return mod::Depth2;
    if (id == FilterBalance)
        return mod::FilterBalance;
    if (id == FmA)
        return mod::FmA;
    if (id == FmB)
        return mod::FmB;
    if (id == Division || id == DelayShift)
        return mod::DelayTime;
    for (int j = 0; j < mod::RouteDepth - mod::Saturation; ++j)
        if (mod::sharedParameters[j] == id)
            return mod::Saturation + j;
    return -1;
}

inline int findFreeRoute(const Patch &p) {
    for (int r = 0; r < mod::routes; ++r)
        if (p[route(r)] == mod::Off)
            return r;
    return -1;
}

inline int countRoutesForTarget(const Patch &p, int target) {
    int count = 0;
    for (int r = 0; r < mod::routes; ++r)
        if (p[route(r)] != mod::Off && int(p[route(r) + 1]) == target)
            ++count;
    return count;
}

} // namespace awakth
