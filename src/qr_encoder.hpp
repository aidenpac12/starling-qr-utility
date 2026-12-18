#pragma once

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/variant/packed_byte_array.hpp>

namespace godot {
    class StarlingQREncoder : public RefCounted {
        GDCLASS(StarlingQREncoder, RefCounted)

        private:
            int scale = 1;
            int ec_level = 0;
            bool add_quiet_zone = true;
        
        protected:
            static void _bind_methods();
        
        public:
            StarlingQREncoder() = default;
            ~StarlingQREncoder() override = default;

            void set_scale(int p_scale);
            int get_scale() const;

            void set_ec_level(int p__ec_level);
            int get_ec_level() const;

            void set_add_quiet_zone(bool p_enabled);
            bool get_add_quiet_zone() const;

            Ref<Image> encode_qr(const PackedByteArray &p_data) const;
    };
}