#ifndef LOGICAL_DEVICE_HPP_INCLUDED
#define LOGICAL_DEVICE_HPP_INCLUDED
#include <vector>
#include <fstream>
#include <string>
#include <iostream>
#include <unordered_map>

#include "vulkan_include.hpp"
#include "vkdispatch.hpp"

namespace vkBasalt
{
    struct DepthImage
    {
        VkImage     image  = VK_NULL_HANDLE;
        VkImageView view   = VK_NULL_HANDLE;
        VkFormat    format = VK_FORMAT_UNDEFINED;
    };

    struct LogicalDevice
    {
        DeviceDispatch   vkd;
        InstanceDispatch vki;
        VkDevice         device;
        VkPhysicalDevice physicalDevice;
        VkInstance       instance;
        VkQueue          queue;
        uint32_t         queueFamilyIndex;
        VkCommandPool    commandPool;
        bool             supportsMutableFormat;

        // Applications can bind memory in a different order than they create images.
        std::unordered_map<VkImage, VkFormat> pendingDepthImages;
        std::vector<DepthImage>               depthImages;

        DepthImage activeDepthImage() const
        {
            return depthImages.empty() ? DepthImage{} : depthImages.front();
        }
    };
} // namespace vkBasalt

#endif // LOGICAL_DEVICE_HPP_INCLUDED
