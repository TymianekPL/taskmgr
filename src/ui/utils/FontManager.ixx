module;
#include <cassert>
export module Utils.Fonts;

import std;
import Windows.Static;

export namespace fonts
{
     enum struct FontStyle : std::uint16_t
     {
          None = 0,
          Bold = 1 << 0,
          Italic = 1 << 1,
          Underline = 1 << 2,
          StrikeOut = 1 << 3
     };

     constexpr FontStyle operator|(FontStyle lhs, FontStyle rhs) noexcept
     {
          return static_cast<FontStyle>(std::to_underlying(lhs) | std::to_underlying(rhs));
     }

     constexpr FontStyle operator&(FontStyle lhs, FontStyle rhs) noexcept
     {
          return static_cast<FontStyle>(std::to_underlying(lhs) & std::to_underlying(rhs));
     }

     constexpr FontStyle& operator|=(FontStyle& lhs, FontStyle rhs) noexcept
     {
          return lhs = lhs | rhs;
     }

     constexpr bool HasStyle(FontStyle value, FontStyle flag) noexcept
     {
          return (value & flag) != FontStyle::None;
     }

     enum struct FontWeight : std::int32_t
     {
          Thin = 100,
          ExtraLight = 200,
          Light = 300,
          Normal = 400,
          Medium = 500,
          SemiBold = 600,
          Bold = 700,
          ExtraBold = 800,
          Black = 900
     };

     enum struct FontCharset : std::uint8_t
     {
          Ansi = 0,
          Default = 1,
          Symbol = 2,
          ShiftJis = 128,
          Hangul = 129,
          Gb2312 = 134,
          Big5 = 136,
          Greek = 161,
          Turkish = 162,
          Vietnamese = 163,
          Hebrew = 177,
          Arabic = 178,
          Baltic = 186,
          Russian = 204,
          Thai = 222,
          EastEurope = 238,
          Oem = 255
     };

     enum struct FontQuality : std::uint8_t
     {
          Default,
          Draft,
          Proof,
          NonAntialiased,
          Antialiased,
          ClearType,
          ClearTypeNatural
     };

     enum struct FontPitch : std::uint8_t
     {
          Default,
          Fixed,
          Variable
     };

     enum struct FontFamily : std::uint8_t
     {
          DontCare,
          Roman,
          Swiss,
          Modern,
          Script,
          Decorative
     };

     enum struct FontPrecision : std::uint8_t
     {
          Default,
          String,
          Character,
          Stroke,
          TrueType,
          Device,
          Raster,
          TrueTypeOnly
     };

     enum struct FontClipPrecision : std::uint8_t
     {
          Default,
          Character,
          Stroke,
          LhAngles,
          TtAlways,
          DfaDisable,
          Embedded
     };

     struct FontDescription
     {
          win32::String face = L"Segoe UI";
          std::int32_t height = -16;
          std::int32_t width = 0;

          std::int32_t escapement = 0;
          std::int32_t orientation = 0;

          FontWeight weight = FontWeight::Normal;
          FontStyle style = FontStyle::None;

          FontCharset charset = FontCharset::Default;
          FontQuality quality = FontQuality::ClearType;

          FontPitch pitch = FontPitch::Default;
          FontFamily family = FontFamily::DontCare;

          FontPrecision precision = FontPrecision::Default;
          FontClipPrecision clipPrecision = FontClipPrecision::Default;

          [[nodiscard]] static FontDescription Default(std::int32_t pixelHeight = -16,
                                                       win32::StringView faceName = L"Segoe UI")
          {
               FontDescription result;

               result.height = pixelHeight;
               result.face = faceName;

               return result;
          }

          auto operator<=>(const FontDescription&) const = default;
     };
     using NativeFont = win32::HFONT;

     namespace detail
     {
          constexpr void HashCombine(std::size_t& seed, std::size_t value) noexcept
          {
               seed ^= value + 0x9e3779b9 + (seed << 6) + (seed >> 2);
          }

          struct FontDescriptionHash
          {
               [[nodiscard]] constexpr std::size_t operator()(const FontDescription& font) const noexcept
               {
                    std::size_t seed = 0;

                    const auto add = [&seed](const auto& value) constexpr
                    {
                         HashCombine(seed, std::hash<std::remove_cvref_t<decltype(value)>>{}(value));
                    };

                    add(font.face);
                    add(font.height);
                    add(font.width);
                    add(font.escapement);
                    add(font.orientation);
                    add(std::to_underlying(font.weight));
                    add(std::to_underlying(font.style));
                    add(std::to_underlying(font.charset));
                    add(std::to_underlying(font.quality));
                    add(std::to_underlying(font.pitch));
                    add(std::to_underlying(font.family));
                    add(std::to_underlying(font.precision));
                    add(std::to_underlying(font.clipPrecision));

                    return seed;
               }
          };

          [[nodiscard]] constexpr win32::LOGFONTW ToNative(const FontDescription& description) noexcept
          {
               win32::LOGFONTW result{};

               result.lfHeight = description.height;
               result.lfWidth = description.width;

               result.lfEscapement = description.escapement;
               result.lfOrientation = description.orientation;

               result.lfWeight = std::to_underlying(description.weight);
               result.lfItalic = HasStyle(description.style, FontStyle::Italic);
               result.lfUnderline = HasStyle(description.style, FontStyle::Underline);
               result.lfStrikeOut = HasStyle(description.style, FontStyle::StrikeOut);

               if (HasStyle(description.style, FontStyle::Bold))
               {
                    result.lfWeight =
                         std::max(result.lfWeight, static_cast<decltype(result.lfWeight)>(FontWeight::Bold));
               }

               result.lfCharSet = std::to_underlying(description.charset);
               result.lfQuality = static_cast<unsigned char>(std::to_underlying(description.quality));
               result.lfPitchAndFamily = static_cast<unsigned char>(std::to_underlying(description.pitch) |
                                                                    (std::to_underlying(description.family) << 4));

               result.lfOutPrecision = std::to_underlying(description.precision);
               result.lfClipPrecision = std::to_underlying(description.clipPrecision);

               const auto count = std::min(description.face.size(), 31uz);

               std::ranges::copy_n(description.face.begin(), count, result.lfFaceName);

               result.lfFaceName[count] = L'\0';
               return result;
          }
     } // namespace detail

     using UnorderedFontCache = std::unordered_map<FontDescription, NativeFont, detail::FontDescriptionHash>;
     using FlatFontCache = std::flat_map<FontDescription, NativeFont>;
     enum struct FontError
     {
          CreationFailed
     };

     template <typename Cache = UnorderedFontCache> class FontManager
     {
     public:
          using HandleType = NativeFont;
          using CachType = Cache;

          explicit FontManager(std::size_t expectedFonts)
          {
               if constexpr (requires(Cache& cache) { cache.reserve(expectedFonts); }) _cache.reserve(expectedFonts);
          }

          FontManager(const FontManager&) = delete;
          FontManager& operator=(const FontManager&) = delete;
          FontManager(FontManager&&) = delete;
          FontManager& operator=(FontManager&&) = delete;

          ~FontManager(void) noexcept
          {
               Clear();
          }

          [[nodiscard]] std::expected<HandleType, FontError> TryGet(const FontDescription& description)
          {
               std::scoped_lock lock(this->_mutex);

               if (const auto it = this->_cache.find(description); it != this->_cache.end()) return it->second;

               const auto native = detail::ToNative(description);

               const auto font = win32::CreateFontIndirectW(&native);

               if (font == nullptr) return std::unexpected(FontError::CreationFailed);

               try
               {
                    const auto [it, inserted] = _cache.try_emplace(description, reinterpret_cast<NativeFont>(font));

                    if (!inserted)
                    {
                         win32::DeleteObject(font);
                         return it->second;
                    }
               }
               catch (...)
               {
                    win32::DeleteObject(font);
                    throw;
               }

               return reinterpret_cast<NativeFont>(font);
          }

          [[nodiscard]] HandleType Get(const FontDescription& description)
          {
               const auto result = TryGet(description);

               return result.value_or(nullptr);
          }

          template <FontStyle Style>
          [[nodiscard]]
          HandleType Get(std::int32_t height, win32::StringView face = L"Segoe UI")
          {
               auto description = FontDescription::Default(height, face);

               description.style = Style;

               return Get(description);
          }

          [[nodiscard]] std::size_t Size(void) const noexcept
          {
               std::scoped_lock lock(this->_mutex);
               return this->_cache.size();
          }

          [[nodiscard]] bool IsEmpty(void) const noexcept
          {
               std::scoped_lock lock(this->_mutex);
               return this->_cache.empty();
          }

          void Clear(void) noexcept
          {
               std::scoped_lock lock(this->_mutex);

               for (const auto font : this->_cache | std::views::values)
               {
                    const auto native = reinterpret_cast<win32::HFONT>(font);

                    if (native != nullptr)
                    {
                         [[maybe_unused]] const bool wasDeleted = win32::DeleteObject(native);

                         assert(wasDeleted && "HFONT deletion failed");
                    }
               }

               this->_cache.clear();
          }

     private:
          mutable std::mutex _mutex;
          Cache _cache;
     };

     class Fonts
     {
     public:
          using Manager = FontManager<UnorderedFontCache>;
          using HandleType = Manager::HandleType;

          explicit Fonts(void) = delete;

          [[nodiscard]] static HandleType Get(const FontDescription& description)
          {
               return Instance().Get(description);
          }

          [[nodiscard]] static std::expected<HandleType, FontError> TryGet(const FontDescription& description)
          {
               return Instance().TryGet(description);
          }

          template <FontStyle Style>
          [[nodiscard]] static HandleType Get(std::int32_t height, win32::StringView face = L"Segoe UI")
          {
               return Instance().template Get<Style>(height, face);
          }

          [[nodiscard]] static std::size_t Size(void) noexcept
          {
               return Instance().Size();
          }

          [[nodiscard]] static bool IsEmpty(void) noexcept
          {
               return Instance().IsEmpty();
          }

     private:
          [[nodiscard]] static FontManager<>& Instance(void)
          {
               static FontManager<> manager{128};
               return manager;
          }
     };
} // namespace fonts
