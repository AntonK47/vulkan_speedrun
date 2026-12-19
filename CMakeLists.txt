cmake_minimum_required(VERSION 4.3)

project(vulkan_speedran LANGUAGES CXX)

set(APPLICATION_NAME "vulkan_speedrun")

find_package(SDL3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(volk CONFIG REQUIRED)
find_package(Vulkan REQUIRED)

add_executable(${APPLICATION_NAME})

target_sources(
	${APPLICATION_NAME}
PRIVATE
	main.cpp
	speedrun_volk_utils.hpp
	speedrun_volk_utils.cpp
	speedrun_dds_loader.hpp
	speedrun_dds_loader.cpp
	speedrun_vulkan.hpp
	speedrun_config.hpp
	speedrun.hpp
)

target_link_libraries(
	${APPLICATION_NAME}
PRIVATE
	SDL3::SDL3
	glm::glm
	volk::volk
	volk::volk_headers
	Vulkan::Vulkan
)

target_compile_features(${APPLICATION_NAME} PUBLIC cxx_std_23)

if(MSVC)
	add_compile_options( /W4 /WX /MP /external:anglebrackets /external:W0)
else()
	add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
	foreach(RESOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")
		list(APPEND commands
			COMMAND ${CMAKE_COMMAND} -E copy_directory 
				${RESOURCE_DIR}
				"${CMAKE_CURRENT_BINARY_DIR}/assets")
	endforeach()
endif()

add_custom_target(CopyAssets ALL COMMAND ${commands})
set_property(TARGET CopyAssets PROPERTY FOLDER "utility")

add_dependencies(${APPLICATION_NAME} CopyAssets)

file(GLOB shader_files "shaders/*.vert" "shaders/*.frag")

set(generated_files)

foreach(shader_file ${shader_files})
	
	get_filename_component(shader_file_name ${shader_file} NAME )
	message(${shader_file_name})

	string(REPLACE "." "_" shader_var_name ${shader_file_name})
	
	add_custom_command(
	OUTPUT 
		"${CMAKE_CURRENT_SOURCE_DIR}/shaders/gen.${shader_file_name}.h"
	COMMAND #add -g for debug information generation
		glslangValidator --variable-name ${shader_var_name}_sprv --target-env vulkan1.4 -o ${CMAKE_CURRENT_SOURCE_DIR}/shaders/gen.${shader_file_name}.h ${shader_file}
	COMMENT
		"generate gen.${shader_file_name}.h file"
	DEPENDS
		${shader_file}
	VERBATIM
	CODEGEN
	)

	list(APPEND generated_files "${CMAKE_CURRENT_SOURCE_DIR}/shaders/gen.${shader_file_name}.h")
endforeach()

add_custom_target(generate_shader_headers
    DEPENDS ${generated_files}
)

add_dependencies(${generated_shader_headers} generate_shader_headers)

add_library(generated_shader_headers INTERFACE)
target_sources(
	generated_shader_headers
PUBLIC
	${generated_files}
)

target_link_libraries(
	${APPLICATION_NAME}
PRIVATE
	generated_shader_headers
)
