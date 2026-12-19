#include <print>

#include "speedrun.hpp"


#include "shaders/gen.example_full_quad.vert.h" //example shader include


/*
	========VOLK usage HINTS========
	volk (vulkan loader) usage
	VkResult result = volkInitialize();
	...
	volkLoadInstance(vkInstance);
	...
	volkLoadDevice(vkDevice);
	================================

	========SDL3 usage HINTS========
	surface creation and usage

	requst extendions for your platform via SDL_Vulkan_GetInstanceExtensions
	...
	create vk instance
	...
	for physical device check presentation support via SDL_Vulkan_GetPresentationSupport
	...

	to create a platform specific serface VkSurfaceKHR, use SDL_Vulkan_CreateSurface

	for surface destruction use SDL_Vulkan_DestroySurface
	================================

	========DescriptorHeap usage HINTS========
	Bindless textures are OPTIONAL, but when you decide to use them, try to make use of the DescriptorHeap extension.
	Here is an example of the DescriptorHeap usage:

	1. create buffer with VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT
	2. create descriptors with vkWriteResourceDescriptorsEXT
    3. descriptor size is heap-type specific; query size via vkGetPhysicalDeviceDescriptorSizeEXT
    4. descriptor heap should have sufficient storage for internal descriptors (reserved) at least
	minResourceHeapReservedRange
	5. on command record time use vkCmdBindSamplerHeapEXT() and/or vkCmdBindResourceHeapEXT() for CBV/UAV/SRV

	note: To get a null descriptor, simply set VkResourceDescriptorDataEXT to null when calling vkWriteResourceDescriptorsEXT
	link: https://docs.vulkan.org/guide/latest/descriptor\_heap.html
	================================

*/

int main()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_Log("SDL_Init failed (%s)", SDL_GetError());
		return 0;
	}

	const auto applicationName = "Vulkan Speedrun";

	SDL_Window* window =
		SDL_CreateWindow(applicationName, 1280, 720, SDL_WINDOW_VULKAN | SDL_WINDOW_HIGH_PIXEL_DENSITY);

	if (!window)
	{
		SDL_Log("SDL_CreateWindow failed (%s)", SDL_GetError());
		SDL_Quit();
		return 0;
	}

	const auto example_compressed_texture_data =
		load_speedrun_texture_from_dds_file("assets/speedrun_compressed_mipped_textures/hummingbird_1024x1024.DDS");

	const auto example_shader_module =
		VkShaderModuleCreateInfo{ .sType	= VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
								  .pNext	= nullptr,
								  .flags	= 0,
								  .codeSize = std::size(example_full_quad_vert_sprv) * sizeof(uint32_t),
								  .pCode	= example_full_quad_vert_sprv };

	bool shouldRun = true;

	while (shouldRun)
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				shouldRun = false;
				break;
			}
		}

		// add your rendering code here
	}


	SDL_DestroyWindow(window);
	SDL_Quit();

	return EXIT_SUCCESS;
}