#ifdef _WIN32
    #include <windows.h>
    #include <mmdeviceapi.h>
    #include <endpointvolume.h>
    #pragma comment(lib, "ole32.lib")
#else
    #include <unistd.h>
    #include <pulse/pulseaudio.h>
    #include <pipewire/pipewire.h>
#endif
#include <iostream>
#include <string>
    static bool SetMasterVolumeToZero()
{
#ifdef _WIN32
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr))
        return false;

    bool success = false;
    IMMDeviceEnumerator* enumerator = nullptr;
    IMMDevice* device = nullptr;
    IAudioEndpointVolume* endpointVolume = nullptr;

    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                          __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&enumerator));
    if (SUCCEEDED(hr))
        hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    if (SUCCEEDED(hr))
        hr = device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                              reinterpret_cast<void**>(&endpointVolume));
    if (SUCCEEDED(hr))
        hr = endpointVolume->SetMasterVolumeLevelScalar(0.0f, nullptr);
    success = SUCCEEDED(hr);

    if (endpointVolume) endpointVolume->Release();
    if (device) device->Release();
    if (enumerator) enumerator->Release();
    CoUninitialize();
    return success;
#else
    return std::system("pactl set-sink-volume @DEFAULT_SINK@ 0%") == 0;
#endif
}

int main()
{
    std::string answer;
    while (true)
    {
        std::cout << "Do you want to change the volume to 0%? (y/n): ";
        if (!std::getline(std::cin, answer))
            return 1;

        if (answer == "y" || answer == "Y")
        {
            if (SetMasterVolumeToZero())
            {
                std::cout << "Volume set to 0%." << std::endl;
                return 0;
            }
            std::cerr << "Failed to change the volume." << std::endl;
            return 1;
        }
        if (answer == "n" || answer == "N")
        {
            return 0;
        }
        std::cout << "Please enter y or n." << std::endl;
    }
}
