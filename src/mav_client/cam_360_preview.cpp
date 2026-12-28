#include "cam_360_preview.h"

#include <dlfcn.h>

#include <utility>

#include "base/log.h"

namespace mavcam {

Cam360Preview::~Cam360Preview() {
    stop();
}

bool Cam360Preview::start(camera360::CaptureCallback callback) {
    if (_camera && _camera->is_streaming()) {
        return true;
    }
    stop();
    _module = dlopen("libcamera360.so.0", RTLD_NOW | RTLD_LOCAL);
    if (!_module) {
        base::LogError() << "Cannot load libcamera360.so.0: " << dlerror();
        return false;
    }
    auto create =
        reinterpret_cast<decltype(&create_360_camera)>(dlsym(_module, "create_360_camera"));
    _destroy = reinterpret_cast<decltype(_destroy)>(dlsym(_module, "destroy_360_camera"));
    if (!create || !_destroy) {
        base::LogError() << "Missing 360 camera factory symbols";
        stop();
        return false;
    }
    _camera = create();
    if (!_camera) {
        base::LogError() << "No supported 360 camera found";
        stop();
        return false;
    }

    _camera->set_log_path("/data/camera/360_cam.log");

    if (!_camera->open() ||
        !_camera->start_capture(camera360::VideoMode::Mode2K, std::move(callback))) {
        base::LogError() << "Cannot start 360 preview: " << _camera->last_error();
        stop();
        return false;
    }
    return true;
}

void Cam360Preview::stop() {
    if (_camera) {
        if (!_camera->stop_capture()) {
            base::LogError() << "Cannot stop 360 capture: " << _camera->last_error();
        }
        if (!_camera->close()) {
            base::LogError() << "Cannot close 360 camera: " << _camera->last_error();
        }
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
