/*
 * Copyright (c) 2026 cathub404-dev
 * WoodMetal Graphics Engine
 * All rights reserved.
 * This is my first project on GitHub.
 */

#pragma once

// Main WoodMetal graphics API
#include "woodmetal/gpu.h"

#include <string>
#include <vector>

namespace WoodMetal {

// Represents a WoodMetal graphics instance
class Instance {
public:
// Initializes the WoodMetal engine
bool create();
};

// Stores information about the physical GPU
class PhysicalDevice {
public:
// GPU device name
std::string name;

// GPU manufacturer
std::string vendor;

// Graphics API used by the device
std::string graphicsAPI;

};

// Forward declaration of the logical graphics device
class Device;

// Manages GPU data buffers
class Buffer {
public:
// Creates a vertex buffer on the GPU
bool create(Device& device, const float* vertices, int count);

// Returns the number of vertices stored
int vertexCount() const;

// Checks whether the buffer was successfully created
bool valid() const;

private:
// Number of vertices stored in the buffer
int count = 0;

// Indicates whether the buffer has been created
bool created = false;

};

// Manages shader modules
class ShaderModule {
public:
// Receives and processes the shader source code
bool create(const char* source);

// Checks whether the shader was successfully compiled
bool valid() const;

private:
// Shader source code
std::string code;

// Indicates whether shader compilation succeeded
bool compiled = false;

};

} // namespace WoodMetal
