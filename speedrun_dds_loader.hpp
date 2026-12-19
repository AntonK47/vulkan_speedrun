#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "speedrun_vulkan.hpp"

using byte_buffer = std::vector<std::byte>;
using byte_buffer_view = std::span<std::byte>;

struct speedrun_texture_data
{
	VkFormat format;
	uint32_t width;
	uint32_t height;
	uint32_t mips;

	std::vector<byte_buffer_view> per_mip_data_views;
	byte_buffer				 pixel_data;
};

speedrun_texture_data load_speedrun_texture_from_dds_file(const char* file);