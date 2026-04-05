#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <map>
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <vector>

// Window Dimensions
const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

// Application Class Creation
class Application {
public:
	void run()
	{
		InitWindow();
		InitVulkan();
		MainLoop();
		CleanUp();
	}
private:
	// Member variables
	GLFWwindow* window;

	// Vulkan Specific objects
	VkInstance instance;
	VkPhysicalDevice physicalDevice;

	// Member functions
	void InitWindow();
	void InitVulkan();
	void MainLoop();
	void CleanUp();

	// Vulkan Specific Functions
	void CreateInstance();
	void PickPhysicalDevice();
	bool IsDeviceSuitable(VkPhysicalDevice);
};

// Function for Window Init
void Application::InitWindow()
{
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

	window = glfwCreateWindow(WIDTH, HEIGHT, "Learning Vulkan", nullptr, nullptr);
}

// Function for Vulkan Init
void Application::InitVulkan()
{
	CreateInstance();
	PickPhysicalDevice();
}

// Function for the Main Event Loop
void Application::MainLoop()
{
	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();
	}
}

// Function for cleanup of memory and utils
void Application::CleanUp()
{
	vkDestroyInstance(instance, nullptr);

	glfwDestroyWindow(window);
	glfwTerminate();
}

// -------------------------------------
// 
// Vulkan Specific Function Declarations
// 
// -------------------------------------

void Application::CreateInstance()
{
	VkApplicationInfo appInfo{};
	appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	appInfo.pApplicationName = "Learning Vulkan";
	appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.pEngineName = "No Engine";
	appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.apiVersion = VK_API_VERSION_1_0;

	VkInstanceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &appInfo;

	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions;

	glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

	createInfo.enabledExtensionCount = glfwExtensionCount;
	createInfo.ppEnabledExtensionNames = glfwExtensions;
	createInfo.enabledLayerCount = 0;

	if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
		throw std::runtime_error("Failes to create VkInstance.");
	}
}

void Application::PickPhysicalDevice()
{
	physicalDevice = VK_NULL_HANDLE;

	uint32_t deviceCount = 0;
	VkResult epd = vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

	if ((epd != VK_SUCCESS) && (epd != VK_INCOMPLETE))
	{
		throw std::runtime_error("Could not enumerate physical devices.");
	}

	if (deviceCount == 0)
	{
		throw std::runtime_error("Failed to find GPUs with Vulkan support.");
	}
	std::vector<VkPhysicalDevice> devices(deviceCount);
	epd = vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

	if ((epd != VK_SUCCESS) && (epd != VK_INCOMPLETE))
	{
		throw std::runtime_error("Could not enumerate physical devices.");
	}

	for (const auto& device : devices)
	{
		if (IsDeviceSuitable(device))
		{
			physicalDevice = device;
			break;
		}
	}

	if (physicalDevice == VK_NULL_HANDLE)
	{
		throw std::runtime_error("Failed to find suitable GPU.");
	}
}

bool Application::IsDeviceSuitable(VkPhysicalDevice device)
{
	return true;
}


// Main thread
int main()
{
	// Application object creation
	Application app;

	// Exception handling block
	try {
		app.run();
	}
	catch (const std::exception& e) {		// ...
		std::cerr << e.what() << std::endl; // JUST IN CASE AND ERROR OCCURS
		return EXIT_FAILURE;				// ...
	}
	return EXIT_SUCCESS;
}