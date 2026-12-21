#pragma once

#include <camera360/cam_360_factory.h>

namespace mavcam {

class Cam360Preview {
public:
    Cam360Preview() = default;
    ~Cam360Preview();
    Cam360Preview(const Cam360Preview &) = delete;
    Cam360Preview &operator=(const Cam360Preview &) = delete;

    // Serialize start and stop. The callback may run before start returns.
    bool start(camera360::CaptureCallback callback);
    void stop();
private:
    void *_module{nullptr};
    camera360::Camera360 *_camera{nullptr};
    decltype(&destroy_360_camera) _destroy{nullptr};
};

}  // namespace mavcam
