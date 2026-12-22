#pragma once

#include <usb_camera.h>

namespace mavcam {

class USBCamPreview {
public:
    USBCamPreview() = default;
    ~USBCamPreview();
    USBCamPreview(const USBCamPreview &) = delete;
    USBCamPreview &operator=(const USBCamPreview &) = delete;

    bool start(const usb_camera::USBCamera::CaptureCallback &callback, void *context);
    void stop();
private:
    void *_module{nullptr};
    usb_camera::USBCamera *_camera{nullptr};
    decltype(&destroy_usb_camera) _destroy{nullptr};
};

}  // namespace mavcam
