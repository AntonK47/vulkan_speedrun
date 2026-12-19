#pragma once

#include "speedrun_config.hpp"

#if USE_VULKAN_HPP
#include <vulkan/vulkan.hpp>
#else
#include "speedrun_volk_utils.hpp"
#endif