#include "Guid.h"

#include <CoreLabs/byte_span.h>
#include <CoreLabs/byte_view.h>
#include <CoreLabs/text/format.h>

#ifdef _WIN32
#include <objbase.h>
#else
#error Not implemented.
#endif



namespace cl7 {


    Guid::Guid()
        : bytes({std::byte{0}})
    {
    }

    Guid::Guid(const std::array<std::byte, 16>& bytes)
        : bytes(bytes)
    {
    }

    Guid::Guid(cl7::u8string_view string)
        : bytes()
    {
        *this = parse(string);
    }

    void Guid::swap(Guid& other) noexcept
    {
        bytes.swap(other.bytes);
    }


    /**
     * Returns true if the GUID does not match 00000000-0000-0000-0000-000000000000.
     */
    bool Guid::is_valid() const
    {
        // Is this ... dirty?
        return bytes[0] != std::byte{0} || std::memcmp(bytes.data(), bytes.data() + 1, 15) != 0;
    }

    /**
     * "Stringifies" this GUID object.
     */
    cl7::u8string Guid::to_string(bool uppercase) const
    {
        const auto hex = cl7::text::format::to_hex(cl7::make_byte_view(bytes), uppercase ? cl7::text::format::HexCase::Upper : cl7::text::format::HexCase::Lower);

        // 8-4-4-4-12 hex digits, dashes in between.
        cl7::u8string string;
        string.reserve(36);
        for (size_t i = 0; i < hex.size(); ++i)
        {
            if (i == 8 || i == 12 || i == 16 || i == 20)
                string.push_back(u8'-');
            string.push_back(hex[i]);
        }

        return string;
    }


    /**
     * Generates a new GUID.
     */
    Guid Guid::generate()
    {
#ifdef _WIN32
        ::GUID _guid;
        HRESULT hresult = ::CoCreateGuid(&_guid);
        assert(SUCCEEDED(hresult));

        std::array<std::byte, 16> bytes = {
            static_cast<std::byte>((_guid.Data1 >> 24) & 0xff),
            static_cast<std::byte>((_guid.Data1 >> 16) & 0xff),
            static_cast<std::byte>((_guid.Data1 >> 8) & 0xff),
            static_cast<std::byte>((_guid.Data1 >> 0) & 0xff),

            static_cast<std::byte>((_guid.Data2 >> 8) & 0xff),
            static_cast<std::byte>((_guid.Data2 >> 0) & 0xff),

            static_cast<std::byte>((_guid.Data3 >> 8) & 0xff),
            static_cast<std::byte>((_guid.Data3 >> 0) & 0xff),

            static_cast<std::byte>(_guid.Data4[0]),
            static_cast<std::byte>(_guid.Data4[1]),

            static_cast<std::byte>(_guid.Data4[2]),
            static_cast<std::byte>(_guid.Data4[3]),
            static_cast<std::byte>(_guid.Data4[4]),
            static_cast<std::byte>(_guid.Data4[5]),
            static_cast<std::byte>(_guid.Data4[6]),
            static_cast<std::byte>(_guid.Data4[7]),
        };

        return Guid(bytes);
#else
        static_assert(false, "Not implemented.");
#endif
    }

    /**
     * Parses the given GUID string.
     */
    Guid Guid::parse(cl7::u8string_view string)
    {
        if (string.length() != 36)
            return {};
        if (string[8] != u8'-' || string[13] != u8'-' || string[18] != u8'-' || string[23] != u8'-')
            return {};

        // Strip the dashes back out, leaving the 32 hex digits `parse_hex` expects.
        cl7::u8string hex;
        hex.reserve(32);
        for (size_t i = 0; i < string.size(); ++i)
        {
            if (i == 8 || i == 13 || i == 18 || i == 23)
                continue;
            hex.push_back(string[i]);
        }

        std::array<std::byte, 16> bytes{};
        if (!cl7::text::format::parse_hex(hex, cl7::make_byte_span(bytes)))
            return {};

        return Guid(bytes);
    }



} // namespace cl7
