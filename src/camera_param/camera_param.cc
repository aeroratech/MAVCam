#include "camera_param.h"

#include "base/log.h"

namespace mavcam {

std::string kDefaultStorePath = "/data/camera/cam_param.bin";

std::string CameraParam::get_value(const std::string &key) {
    return _root[key].asString();
}

bool CameraParam::set_value(const std::string &key, const std::string &value) {
    std::ofstream ofs(kDefaultStorePath, std::ofstream::trunc);
    if (!ofs.is_open()) {
        base::LogError() << "Error: Could not open file " << kDefaultStorePath << " for writing";
        return false;
    }

    Json::StreamWriterBuilder writerBuilder;
    writerBuilder["indentation"] = "    ";
    std::unique_ptr<Json::StreamWriter> writer(writerBuilder.newStreamWriter());
    _root[key] = value;
    if (key == "CAM_DIS_MODE") {
        _root["CAM_DIS_MODE_VERSION"] = "22";
    }
    writer->write(_root, &ofs);  // write back to file
    ofs.close();
    return true;
}

CameraParam::CameraParam() {
    _ifstream.open(kDefaultStorePath, std::ifstream::binary);
    if (!_ifstream.is_open()) {
        base::LogError() << "Error: Could not open file ";
        return;
    }
    Json::CharReaderBuilder builder;
    builder["collectComments"] = true;
    JSONCPP_STRING errs;
    if (!parseFromStream(builder, _ifstream, &_root, &errs)) {
        base::LogError() << errs;
        _ifstream.close();
        return;
    }
    // D64TR v22 inserted Quad View before Superimpose and Mix. Save the new IDs
    // and their version together on the next settings write.
    if (_root.isMember("CAM_DIS_MODE") && !_root.isMember("CAM_DIS_MODE_VERSION")) {
        const auto mode = _root["CAM_DIS_MODE"].asString();
        if (mode == "9" || mode == "10") {
            _root["CAM_DIS_MODE"] = mode == "9" ? "10" : "11";
        }
        _root["CAM_DIS_MODE_VERSION"] = "22";
    }
    base::LogDebug() << "Init camera param " << _root;
    _ifstream.close();
}

CameraParam::~CameraParam() {}

}  // namespace mavcam