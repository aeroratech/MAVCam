#pragma once

#include <mavsdk/plugins/camera/camera.h>
#include <mavsdk/plugins/camera_server/camera_server.h>

#include <string>
#include <vector>

namespace mavcam {

// Values match CAM_DIS_MODE in D64TR.xml and are stored in the camera settings.
// SBS lists left then right. PIP, Superimpose and Mix list primary then secondary.
enum class PreviewMode {
    RGB_ONLY = 0,      ///< Fullscreen RGB.
    IR_ONLY = 1,       ///< Fullscreen infrared.
    C360_ONLY = 2,     ///< Fullscreen 360 camera.
    USB_ONLY = 3,      ///< Fullscreen USB camera.
    C360_IR_PIP = 4,   ///< 360 main image with an infrared inset.
    C360_IR_SBS = 5,   ///< 360 on the left, infrared on the right.
    C360_USB_PIP = 6,  ///< 360 main image with a USB inset.
    IR_USB_SBS = 7,    ///< Infrared on the left, USB on the right.
    RGB_USB_SBS = 8,   ///< RGB on the left, USB on the right.
    QUAD_VIEW = 9,     ///< RGB and infrared above 360 and USB, from left to right.
    RGB_IR_SUPERIMPOSE = 10,  ///< RGB with a centered infrared overlay.
    RGB_IR_MIX = 11,          ///< RGB blended with a translucent infrared overlay.
};

enum class SensorMode {
    Normal, /**< @brief only enable rgb stream. */
    IR,     /**< @brief only enable ir stream. */
    Dual,   /**< @brief enable rgb and ir both */
};

class CameraClient {
public:
    virtual ~CameraClient() {}
protected:
    CameraClient() {}
public:  // operation
    virtual mavsdk::CameraServer::Result take_photo(int index) = 0;
    virtual mavsdk::CameraServer::Result start_video() = 0;
    virtual mavsdk::CameraServer::Result stop_video() = 0;
    virtual mavsdk::CameraServer::Result start_video_streaming(int stream_id) = 0;
    virtual mavsdk::CameraServer::Result stop_video_streaming(int stream_id) = 0;
    virtual mavsdk::CameraServer::Result set_mode(mavsdk::CameraServer::Mode mode) = 0;
    virtual mavsdk::CameraServer::Result format_storage(int storage_id) = 0;
    /**
     * @brief the reset_settings is async, so need callback to get result
     */
    virtual mavsdk::CameraServer::Result reset_settings(
        std::function<void(mavsdk::CameraServer::Result)> callback) = 0;
    virtual mavsdk::CameraServer::Result set_timestamp(int64_t time_unix_msec) = 0;
    virtual mavsdk::CameraServer::Result set_zoom_range(float range) = 0;
    virtual bool enable_tracking_point(float point_x, float point_y) = 0;
    virtual bool disable_tracking() = 0;
public:  // subscribe
    virtual mavsdk::CameraServer::Result fill_information(
        mavsdk::CameraServer::Information &information) = 0;
    virtual mavsdk::CameraServer::Result fill_video_stream_info(
        std::vector<mavsdk::CameraServer::VideoStreamInfo> &video_stream_infos) = 0;
    virtual mavsdk::CameraServer::Result fill_storage_information(
        mavsdk::CameraServer::StorageInformation &storage_information) = 0;
    virtual mavsdk::CameraServer::Result fill_capture_status(
        mavsdk::CameraServer::CaptureStatus &capture_status) = 0;
    virtual mavsdk::CameraServer::Result fill_settings(
        mavsdk::CameraServer::Settings &settings) = 0;
public:  // settings
    virtual mavsdk::CameraServer::Result retrieve_current_settings(
        std::vector<mavsdk::Camera::Setting> &settings) = 0;
    virtual mavsdk::CameraServer::Result set_setting(mavsdk::Camera::Setting setting) = 0;
    virtual std::pair<mavsdk::CameraServer::Result, mavsdk::Camera::Setting> get_setting(
        mavsdk::Camera::Setting setting) const = 0;
};

CameraClient *CreateLocalCameraClient(const std::string &rtsp_ip);
CameraClient *CreateRpcCameraClient(int rpc_port);

}  // namespace mavcam
