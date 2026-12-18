#include "qr_encoder.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <cstring>
#include <vector>

#include "CreateBarcode.h"
#include "WriteBarcode.h"

using namespace godot;

void StarlingQREncoder::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_scale", "scale"), &StarlingQREncoder::set_scale);
    ClassDB::bind_method(D_METHOD("get_scale"), &StarlingQREncoder::get_scale);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "scale"), "set_scale", "get_scale");

    ClassDB::bind_method(D_METHOD("set_ec_level", "ec_level"), &StarlingQREncoder::set_ec_level);
    ClassDB::bind_method(D_METHOD("get_ec_level"), &StarlingQREncoder::get_ec_level);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "ec_level", PROPERTY_HINT_ENUM, "L (7%),M (15%),Q (25%),H (30%)"), "set_ec_level", "get_ec_level");

    ClassDB::bind_method(D_METHOD("set_add_quiet_zone", "enabled"), &StarlingQREncoder::set_add_quiet_zone);
    ClassDB::bind_method(D_METHOD("get_add_quiet_zone"), &StarlingQREncoder::get_add_quiet_zone);
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "add_quiet_zone"), "set_add_quiet_zone", "get_add_quiet_zone");

    ClassDB::bind_method(D_METHOD("encode_qr", "data"), &StarlingQREncoder::encode_qr);
}

void StarlingQREncoder::set_scale(int p_scale) { scale = p_scale > 0 ? p_scale : 1; }
int StarlingQREncoder::get_scale() const { return scale; }

void StarlingQREncoder::set_ec_level(int p_ec_level) { ec_level = (p_ec_level >= 0 && p_ec_level <= 3) ? p_ec_level : 0; }
int StarlingQREncoder::get_ec_level() const { return ec_level; }

void StarlingQREncoder::set_add_quiet_zone(bool p_enabled) { add_quiet_zone = p_enabled; }
bool StarlingQREncoder::get_add_quiet_zone() const { return add_quiet_zone; }

Ref<Image> StarlingQREncoder::encode_qr(const PackedByteArray &p_data) const {
    if (p_data.is_empty()) {
        return Ref<Image>();
    }

    static const char *ec_levels[] = { "ecLevel=L", "ecLevel=M", "ecLevel=Q", "ecLevel=H" };

    ZXing::CreatorOptions creator_opts(ZXing::BarcodeFormat::QRCode, ec_levels[ec_level]);

    auto barcode = ZXing::CreateBarcodeFromBytes(p_data.ptr(), p_data.size(), creator_opts);

    ZXing::WriterOptions writer_opts;
    writer_opts.scale(scale);
    writer_opts.addQuietZones(add_quiet_zone);
    writer_opts.addHRT(false);

    auto zxing_img = ZXing::WriteBarcodeToImage(barcode, writer_opts);
    
    int w = zxing_img.width();
    int h = zxing_img.height();
    int total_bytes = w * h;

    PackedByteArray out_bytes;
    out_bytes.resize(total_bytes);
    std::memcpy(out_bytes.ptrw(), zxing_img.data(), total_bytes);

    return Image::create_from_data(w, h, false, Image::FORMAT_L8, out_bytes);
}