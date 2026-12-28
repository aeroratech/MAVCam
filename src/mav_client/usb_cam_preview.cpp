#include "usb_cam_preview.h"

#include <dlfcn.h>

#include <chrono>
#include <thread>

#include "base/log.h"

namespace mavcam {

USBCamPreview::~USBCamPreview() {
    stop();
}

bool USBCamPreview::start(const usb_camera::USBCamera::CaptureCallback &callback, void *context) {
    if (_camera) {
        return true;
    }
    _module = dlopen("libusb_camera.so.0", RTLD_NOW | RTLD_LOCAL);
    if (!_module) {
        base::LogError() << "Cannot load libusb_camera.so.0: " << dlerror();
        return false;
    }
    auto create =
        reinterpret_cast<decltype(&create_usb_camera)>(dlsym(_module, "create_usb_camera"));
    _destroy = reinterpret_cast<decltype(_destroy)>(dlsym(_module, "destroy_usb_camera"));
    if (!create || !_destroy) {
        base::LogError() << "Missing USB camera factory symbols";
        stop();
        return false;
    }
    _camera = create();
    if (!_camera) {
        base::LogError() << "Cannot create USB camera instance";
        stop();
        return false;
    }

    _camera->set_log_path("/data/camera/usb_cam.log");

    // The UVC node can still be re-enumerating when the 360 camera enters LIVE mode.
    constexpr int max_retries = 10;
    for (int retry = 0; !_camera->open(usb_camera::Options{}); ++retry) {
        if (retry == max_retries) {
            base::LogError() << "USB camera unavailable after " << max_retries << " retries";
            stop();
            return false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    if (!_camera->start_capture(callback, context)) {
        base::LogError() << "Cannot start USB camera preview";
        stop();
        return false;
    }
    return true;
}

void USBCamPreview::stop() {
    if (_camera) {
        _camera->stop_capture();
        _destroy(_camera);
        _camera = nullptr;
    }
    if (_module) {
        dlclose(_module);
        _module = nullptr;
        _destroy = nullptr;
    }
}

}  // namespace mavcam
