/*
 * Copyright (C) 2024 LibreMobileOS Foundation
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include "CameraProviderExtension.h"

#include <fstream>
#include <unistd.h>

static const std::string kTorchLedPaths[] = {
        "/sys/devices/platform/11f00000.i2c5/i2c-5/5-0034/mt6360_pmu_fled.3.auto/mt6360_pmu_fled.0/rt-flash-led.0/flashlight/mt-flash-led1/torch_brightness",
        "/sys/devices/platform/11f00000.i2c5/i2c-5/5-0034/mt6360_pmu_fled.3.auto/mt6360_pmu_fled.1/rt-flash-led.1/flashlight/mt-flash-led2/torch_brightness",
};

static const char kTorchMaxBrightness[] = "torch_max_brightness";

template <typename T>
static void setValue(const std::string& path, const T& value) {
    std::ofstream file(path);
    file << value;
}

template <typename T>
static T readValue(const std::string& path, const T& def) {
    std::ifstream file(path);
    T result;
    file >> result;
    return file.fail() ? def : result;
}

static std::string torchPath(const std::string& attr) {
    return kTorchLedPaths[0].substr(0, kTorchLedPaths[0].rfind('/')) + "/" + attr;
}

bool supportsTorchStrengthControlExt() {
    return access(kTorchLedPaths[0].c_str(), W_OK) == 0;
}

int32_t getTorchDefaultStrengthLevelExt() {
    return 7;
}

int32_t getTorchMaxStrengthLevelExt() {
    return readValue(torchPath(kTorchMaxBrightness), 31);
}

int32_t getTorchStrengthLevelExt() {
    return readValue(kTorchLedPaths[0], 0);
}

void setTorchStrengthLevelExt(int32_t torchStrength, bool enabled) {
    if (!enabled || torchStrength <= 0) {
        return;
    }
    for (const auto& path : kTorchLedPaths) {
        setValue(path, torchStrength);
    }
}