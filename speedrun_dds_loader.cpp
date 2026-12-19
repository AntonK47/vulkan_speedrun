#include "speedrun_dds_loader.hpp"

#include <algorithm>
#include <array>
#include <assert.h>
#include <filesystem>
#include <fstream>
#include <ranges>

namespace
{
	using DWORD = uint32_t;
	using UINT	= uint32_t;

	enum D3D10_RESOURCE_DIMENSION
	{
		D3D10_RESOURCE_DIMENSION_UNKNOWN   = 0,
		D3D10_RESOURCE_DIMENSION_BUFFER	   = 1,
		D3D10_RESOURCE_DIMENSION_TEXTURE1D = 2,
		D3D10_RESOURCE_DIMENSION_TEXTURE2D = 3,
		D3D10_RESOURCE_DIMENSION_TEXTURE3D = 4
	};

	enum DXGI_FORMAT
	{
		DXGI_FORMAT_UNKNOWN									= 0,
		DXGI_FORMAT_R32G32B32A32_TYPELESS					= 1,
		DXGI_FORMAT_R32G32B32A32_FLOAT						= 2,
		DXGI_FORMAT_R32G32B32A32_UINT						= 3,
		DXGI_FORMAT_R32G32B32A32_SINT						= 4,
		DXGI_FORMAT_R32G32B32_TYPELESS						= 5,
		DXGI_FORMAT_R32G32B32_FLOAT							= 6,
		DXGI_FORMAT_R32G32B32_UINT							= 7,
		DXGI_FORMAT_R32G32B32_SINT							= 8,
		DXGI_FORMAT_R16G16B16A16_TYPELESS					= 9,
		DXGI_FORMAT_R16G16B16A16_FLOAT						= 10,
		DXGI_FORMAT_R16G16B16A16_UNORM						= 11,
		DXGI_FORMAT_R16G16B16A16_UINT						= 12,
		DXGI_FORMAT_R16G16B16A16_SNORM						= 13,
		DXGI_FORMAT_R16G16B16A16_SINT						= 14,
		DXGI_FORMAT_R32G32_TYPELESS							= 15,
		DXGI_FORMAT_R32G32_FLOAT							= 16,
		DXGI_FORMAT_R32G32_UINT								= 17,
		DXGI_FORMAT_R32G32_SINT								= 18,
		DXGI_FORMAT_R32G8X24_TYPELESS						= 19,
		DXGI_FORMAT_D32_FLOAT_S8X24_UINT					= 20,
		DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS				= 21,
		DXGI_FORMAT_X32_TYPELESS_G8X24_UINT					= 22,
		DXGI_FORMAT_R10G10B10A2_TYPELESS					= 23,
		DXGI_FORMAT_R10G10B10A2_UNORM						= 24,
		DXGI_FORMAT_R10G10B10A2_UINT						= 25,
		DXGI_FORMAT_R11G11B10_FLOAT							= 26,
		DXGI_FORMAT_R8G8B8A8_TYPELESS						= 27,
		DXGI_FORMAT_R8G8B8A8_UNORM							= 28,
		DXGI_FORMAT_R8G8B8A8_UNORM_SRGB						= 29,
		DXGI_FORMAT_R8G8B8A8_UINT							= 30,
		DXGI_FORMAT_R8G8B8A8_SNORM							= 31,
		DXGI_FORMAT_R8G8B8A8_SINT							= 32,
		DXGI_FORMAT_R16G16_TYPELESS							= 33,
		DXGI_FORMAT_R16G16_FLOAT							= 34,
		DXGI_FORMAT_R16G16_UNORM							= 35,
		DXGI_FORMAT_R16G16_UINT								= 36,
		DXGI_FORMAT_R16G16_SNORM							= 37,
		DXGI_FORMAT_R16G16_SINT								= 38,
		DXGI_FORMAT_R32_TYPELESS							= 39,
		DXGI_FORMAT_D32_FLOAT								= 40,
		DXGI_FORMAT_R32_FLOAT								= 41,
		DXGI_FORMAT_R32_UINT								= 42,
		DXGI_FORMAT_R32_SINT								= 43,
		DXGI_FORMAT_R24G8_TYPELESS							= 44,
		DXGI_FORMAT_D24_UNORM_S8_UINT						= 45,
		DXGI_FORMAT_R24_UNORM_X8_TYPELESS					= 46,
		DXGI_FORMAT_X24_TYPELESS_G8_UINT					= 47,
		DXGI_FORMAT_R8G8_TYPELESS							= 48,
		DXGI_FORMAT_R8G8_UNORM								= 49,
		DXGI_FORMAT_R8G8_UINT								= 50,
		DXGI_FORMAT_R8G8_SNORM								= 51,
		DXGI_FORMAT_R8G8_SINT								= 52,
		DXGI_FORMAT_R16_TYPELESS							= 53,
		DXGI_FORMAT_R16_FLOAT								= 54,
		DXGI_FORMAT_D16_UNORM								= 55,
		DXGI_FORMAT_R16_UNORM								= 56,
		DXGI_FORMAT_R16_UINT								= 57,
		DXGI_FORMAT_R16_SNORM								= 58,
		DXGI_FORMAT_R16_SINT								= 59,
		DXGI_FORMAT_R8_TYPELESS								= 60,
		DXGI_FORMAT_R8_UNORM								= 61,
		DXGI_FORMAT_R8_UINT									= 62,
		DXGI_FORMAT_R8_SNORM								= 63,
		DXGI_FORMAT_R8_SINT									= 64,
		DXGI_FORMAT_A8_UNORM								= 65,
		DXGI_FORMAT_R1_UNORM								= 66,
		DXGI_FORMAT_R9G9B9E5_SHAREDEXP						= 67,
		DXGI_FORMAT_R8G8_B8G8_UNORM							= 68,
		DXGI_FORMAT_G8R8_G8B8_UNORM							= 69,
		DXGI_FORMAT_BC1_TYPELESS							= 70,
		DXGI_FORMAT_BC1_UNORM								= 71,
		DXGI_FORMAT_BC1_UNORM_SRGB							= 72,
		DXGI_FORMAT_BC2_TYPELESS							= 73,
		DXGI_FORMAT_BC2_UNORM								= 74,
		DXGI_FORMAT_BC2_UNORM_SRGB							= 75,
		DXGI_FORMAT_BC3_TYPELESS							= 76,
		DXGI_FORMAT_BC3_UNORM								= 77,
		DXGI_FORMAT_BC3_UNORM_SRGB							= 78,
		DXGI_FORMAT_BC4_TYPELESS							= 79,
		DXGI_FORMAT_BC4_UNORM								= 80,
		DXGI_FORMAT_BC4_SNORM								= 81,
		DXGI_FORMAT_BC5_TYPELESS							= 82,
		DXGI_FORMAT_BC5_UNORM								= 83,
		DXGI_FORMAT_BC5_SNORM								= 84,
		DXGI_FORMAT_B5G6R5_UNORM							= 85,
		DXGI_FORMAT_B5G5R5A1_UNORM							= 86,
		DXGI_FORMAT_B8G8R8A8_UNORM							= 87,
		DXGI_FORMAT_B8G8R8X8_UNORM							= 88,
		DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM				= 89,
		DXGI_FORMAT_B8G8R8A8_TYPELESS						= 90,
		DXGI_FORMAT_B8G8R8A8_UNORM_SRGB						= 91,
		DXGI_FORMAT_B8G8R8X8_TYPELESS						= 92,
		DXGI_FORMAT_B8G8R8X8_UNORM_SRGB						= 93,
		DXGI_FORMAT_BC6H_TYPELESS							= 94,
		DXGI_FORMAT_BC6H_UF16								= 95,
		DXGI_FORMAT_BC6H_SF16								= 96,
		DXGI_FORMAT_BC7_TYPELESS							= 97,
		DXGI_FORMAT_BC7_UNORM								= 98,
		DXGI_FORMAT_BC7_UNORM_SRGB							= 99,
		DXGI_FORMAT_AYUV									= 100,
		DXGI_FORMAT_Y410									= 101,
		DXGI_FORMAT_Y416									= 102,
		DXGI_FORMAT_NV12									= 103,
		DXGI_FORMAT_P010									= 104,
		DXGI_FORMAT_P016									= 105,
		DXGI_FORMAT_420_OPAQUE								= 106,
		DXGI_FORMAT_YUY2									= 107,
		DXGI_FORMAT_Y210									= 108,
		DXGI_FORMAT_Y216									= 109,
		DXGI_FORMAT_NV11									= 110,
		DXGI_FORMAT_AI44									= 111,
		DXGI_FORMAT_IA44									= 112,
		DXGI_FORMAT_P8										= 113,
		DXGI_FORMAT_A8P8									= 114,
		DXGI_FORMAT_B4G4R4A4_UNORM							= 115,
		DXGI_FORMAT_P208									= 130,
		DXGI_FORMAT_V208									= 131,
		DXGI_FORMAT_V408									= 132,
		DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE			= 189,
		DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE = 190,
		DXGI_FORMAT_A4B4G4R4_UNORM							= 191,
		DXGI_FORMAT_FORCE_UINT								= 0xffffffff
	};

	struct DDS_PIXELFORMAT
	{
		DWORD dwSize;
		DWORD dwFlags;
		DWORD dwFourCC;
		DWORD dwRGBBitCount;
		DWORD dwRBitMask;
		DWORD dwGBitMask;
		DWORD dwBBitMask;
		DWORD dwABitMask;
	};

	struct DDS_HEADER
	{
		DWORD			dwSize;
		DWORD			dwFlags;
		DWORD			dwHeight;
		DWORD			dwWidth;
		DWORD			dwPitchOrLinearSize;
		DWORD			dwDepth;
		DWORD			dwMipMapCount;
		DWORD			dwReserved1[11];
		DDS_PIXELFORMAT ddspf;
		DWORD			dwCaps;
		DWORD			dwCaps2;
		DWORD			dwCaps3;
		DWORD			dwCaps4;
		DWORD			dwReserved2;
	};

	struct DDS_HEADER_DXT10
	{
		DXGI_FORMAT				 dxgiFormat;
		D3D10_RESOURCE_DIMENSION resourceDimension;
		UINT					 miscFlag;
		UINT					 arraySize;
		UINT					 miscFlags2;
	};


	uint32_t mip_size_in_bytes(const uint32_t base_width,
							   const uint32_t base_height,
							   const uint32_t bpp,
							   const uint32_t mip_level,
							   const bool	  is_compressed)
	{
		const auto width  = base_width >> mip_level;
		const auto height = base_height >> mip_level;
		const auto w	  = uint32_t{ (width + 3) / 4 };
		const auto h	  = uint32_t{ (height + 3) / 4 };
		const auto size =
			is_compressed ? std::max(uint32_t{ 1 }, w) * std::max(uint32_t{ 1 }, h) * uint32_t{ 16 } : width * height;

		return size * bpp;
	}
} // namespace

speedrun_texture_data load_speedrun_texture_from_dds_file(const char* file)
{
	const auto file_path = std::filesystem::current_path() / std::filesystem::path{ file };

	assert(std::filesystem::is_regular_file(file_path));

	auto file_stream = std::fstream{ file_path, std::ios::in | std::ios::binary };

	assert(file_stream.is_open());


	constexpr auto dds_cc		   = 0x20534444;
	constexpr auto reversed_dds_cc = 0x44445320; // not implemented

	auto four_cc = uint32_t{};

	file_stream.read(reinterpret_cast<char*>(&four_cc), sizeof(four_cc));

	assert(four_cc == dds_cc);

	auto dds_header = DDS_HEADER{};

	file_stream.read(reinterpret_cast<char*>(&dds_header), sizeof(DDS_HEADER));

	constexpr auto dx10_header_format_cc = 0x30315844; //"DX10"

	assert(((dds_header.ddspf.dwFlags & 0x4) != 0u) && (dds_header.ddspf.dwFourCC == dx10_header_format_cc));

	auto dx10_header = DDS_HEADER_DXT10{};

	file_stream.read(reinterpret_cast<char*>(&dx10_header), sizeof(DDS_HEADER_DXT10));

	assert(dx10_header.dxgiFormat == DXGI_FORMAT_BC7_UNORM);
	assert(dx10_header.resourceDimension == D3D10_RESOURCE_DIMENSION_TEXTURE2D);

	const auto mip_count	 = dds_header.dwMipMapCount;
	const auto width		 = dds_header.dwWidth;
	const auto height		 = dds_header.dwHeight;
	const auto format		 = VK_FORMAT_BC7_UNORM_BLOCK;
	const auto bpp			 = 1;
	const auto is_compressed = true;


	auto mips = std::views::iota(0u, mip_count);
	auto total_pixel_data_size_in_bytes =
		std::ranges::fold_left(mips, 0, [&](uint32_t total_bytes, uint32_t mip)
							   { return total_bytes + mip_size_in_bytes(width, height, bpp, mip, is_compressed); });

	const auto pixel_data_location_start = file_stream.tellg();
	file_stream.seekg(0, std::ios::end);
	const auto pixel_data_location_end = file_stream.tellg();
	file_stream.seekg(pixel_data_location_start);

	const auto pixel_data_bytes = pixel_data_location_end - pixel_data_location_start;

	assert(pixel_data_bytes == total_pixel_data_size_in_bytes);

	auto texture_data = speedrun_texture_data{};

	texture_data.mips	= mip_count;
	texture_data.width	= width;
	texture_data.height = height;
	texture_data.format = format;

	texture_data.pixel_data.resize(total_pixel_data_size_in_bytes);

	file_stream.read(reinterpret_cast<char*>(texture_data.pixel_data.data()), total_pixel_data_size_in_bytes);

	texture_data.per_mip_data_views.reserve(mip_count);

	auto mip_pixel_data_offset = uint32_t{};

	for (auto mip = 0u; mip < mip_count; mip++)
	{
		auto size_in_bytes = mip_size_in_bytes(width, height, bpp, mip, is_compressed);

		auto pixel_data_view =
			byte_buffer_view{ texture_data.pixel_data.data() + mip_pixel_data_offset, size_in_bytes };


		texture_data.per_mip_data_views.push_back(pixel_data_view);

		mip_pixel_data_offset += size_in_bytes;
	}

	assert(mip_pixel_data_offset == total_pixel_data_size_in_bytes);

	return texture_data;
}
