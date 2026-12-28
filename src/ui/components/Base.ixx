export module UI.Component:Base;

import Windows.Static;
import std;
import UI.Window;

namespace ui
{
     export class IComponent;

     class UIContext
     {
     public:
          struct Locus
          {
               std::vector<win32::String> path{};
               const std::type_info* typeInfo = nullptr;

               bool operator==(const Locus& other) const
               {
                    if (path != other.path) return false;
                    if (typeInfo == other.typeInfo) return true;
                    if (!typeInfo || !other.typeInfo) return false;
                    return *typeInfo == *other.typeInfo;
               }
          };
          struct LocusHash
          {
               constexpr std::size_t operator()(const Locus& locus) const
               {
                    std::size_t seed = 0;
                    for (const auto& segment : locus.path)
                         seed ^= std::hash<win32::String>{}(segment) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

                    if (locus.typeInfo)
                         seed ^= std::type_index(*locus.typeInfo).hash_code() + 0x9e3779b9 + (seed << 6) + (seed >> 2);

                    return seed;
               }
          };

          template <typename T> std::vector<T*> Find(void) const
          {
               std::vector<T*> results{};
               for (const auto& [locus, component] : this->_lookupTable)
                    if (auto* matched = dynamic_cast<T*>(component)) results.push_back(matched);

               return results;
          }
          template <typename T> std::vector<T*> Find(const std::vector<win32::String>& prefixPath) const
          {
               std::vector<T*> results{};
               for (const auto& [locus, component] : this->_lookupTable)
                    if (locus.path.size() >= prefixPath.size() &&
                        std::equal(prefixPath.begin(), prefixPath.end(), locus.path.begin()))
                         if (auto* matched = dynamic_cast<T*>(component)) results.push_back(matched);

               return results;
          }
          template <typename T> std::vector<T*> Find(const win32::String& prefixPath) const
          {
               auto parts = prefixPath | std::views::split(win32::String{L"::"}) |
                            std::views::transform(
                                 [](auto&& part)
                                 {
                                      return win32::String(part.begin(), part.end());
                                 });

               std::vector<win32::String> segments(parts.begin(), parts.end());

               return Find<T>(segments);
          }

          static std::vector<win32::String> SplitPath(const win32::String& path)
          {
               auto parts = path | std::views::split(win32::String{L"::"}) |
                            std::views::transform(
                                 [](auto&& part)
                                 {
                                      return win32::String(part.begin(), part.end());
                                 });

               return {parts.begin(), parts.end()};
          }
          template <typename T>
          std::vector<T*> Find(const std::vector<win32::String>& contextPath,
                               const std::vector<win32::String>& relativePath) const
          {
               for (std::size_t depth = contextPath.size() + 1; depth-- > 0;)
               {
                    std::vector<win32::String> candidate{contextPath.begin(), contextPath.begin() + depth};

                    candidate.append_range(relativePath);

                    auto results = Find<T>(candidate);

                    if (!results.empty()) return results;
               }

               return {};
          }

          template <typename T>
          std::vector<T*> Find(const std::vector<win32::String>& contextPath, const win32::String& relativePath) const
          {
               return Find<T>(contextPath, SplitPath(relativePath));
          }

          template <typename T>
          T* FindOne(const std::vector<win32::String>& contextPath,
                     const std::vector<win32::String>& relativePath) const
          {
               auto results = Find<T>(contextPath, relativePath);

               return results.empty() ? nullptr : results.front();
          }

          template <typename T>
          T* FindOne(const std::vector<win32::String>& contextPath, const win32::String& relativePath) const
          {
               return FindOne<T>(contextPath, SplitPath(relativePath));
          }

          void Register(Locus locus, IComponent* component)
          {
               this->_lookupTable[std::move(locus)] = component;
          }
          void Unregister(Locus locus)
          {
               this->_lookupTable.erase(std::move(locus));
          }

     private:
          std::unordered_map<Locus, IComponent*, LocusHash> _lookupTable;
     };

     export class IContainer;

     export class IComponent
     {
     public:
          explicit IComponent(win32::String id) : _id(std::move(id))
          {
          }
          virtual ~IComponent(void) = default;

          virtual void OnPaint(win32::HDC hDeviceContext) = 0;
          virtual void OnMouseDown(MouseButton button, std::size_t x, std::size_t y) = 0;
          virtual void OnMouseUp(MouseButton button, std::size_t x, std::size_t y) = 0;
          virtual void OnMount(UIContext& context)
          {
               this->_contextRef = &context;
               context.Register(UIContext::Locus{.path = GetPath(), .typeInfo = &typeid(*this)}, this);
          }
          virtual void OnInvalidate(void);

          [[nodiscard]] std::vector<win32::String> GetPath(void) const noexcept;
          [[nodiscard]] std::vector<std::string> GetPathUTF8(void) const noexcept;

          [[nodiscard]] const IContainer& GetParent(void) const
          {
               if (this->_parentRef == nullptr) throw std::runtime_error("component is not a child");
               return *this->_parentRef;
          }
          [[nodiscard]] IContainer& GetParent(void)
          {
               return const_cast<IContainer&>(std::as_const(*this).GetParent());
          }

          [[nodiscard]] const UIContext& GetContext(void) const
          {
               if (this->_contextRef == nullptr)
                    throw std::runtime_error(std::format("component '{:s}' was unmounted",
                                                         this->GetPathUTF8() | std::views::join_with(':')));

               return *this->_contextRef;
          }
          [[nodiscard]] UIContext& GetContext(void)
          {
               if (this->_contextRef == nullptr)
                    throw std::runtime_error(std::format("component '{:s}' was unmounted",
                                                         this->GetPathUTF8() | std::views::join_with(':')));

               return *this->_contextRef;
          }

          [[nodiscard]] virtual std::size_t GetWidth(void) const = 0;
          [[nodiscard]] virtual std::size_t GetHeight(void) const = 0;
          [[nodiscard]] std::size_t GetX(void) const noexcept
          {
               return this->_x;
          }
          [[nodiscard]] std::size_t GetY(void) const noexcept
          {
               return this->_y;
          }
          void Move(std::size_t x, std::size_t y) noexcept
          {
               this->_x = x;
               this->_y = y;
               OnInvalidate();
          }

          template <typename T> std::vector<T*> Find(void) const
          {
               return GetContext().Find<T>();
          }

          template <typename T> T* FindOne(void) const
          {
               auto results = Find<T>();

               return results.empty() ? nullptr : results.front();
          }

          template <typename T> std::vector<T*> Find(const win32::String& path) const
          {
               return GetContext().Find<T>(GetPath(), path);
          }

          template <typename T> T* FindOne(const win32::String& path) const
          {
               return GetContext().FindOne<T>(GetPath(), path);
          }

     private:
          IContainer* _parentRef = nullptr;
          UIContext* _contextRef = nullptr;
          win32::String _id;
          std::size_t _x{};
          std::size_t _y{};

          friend class IContainer;
     };

     export using ComponentPointer = std::unique_ptr<IComponent>;

     export class IContainer : public IComponent
     {
     public:
          explicit IContainer(win32::String id) : IComponent(std::move(id))
          {
          }

          void AppendChild(std::unique_ptr<IComponent> component)
          {
               auto* ptr = component.get();
               this->_children.push_back(std::move(component));
               ptr->_parentRef = this;
               ptr->OnMount(this->GetContext());
          }
          void OnMount(UIContext& context) override
          {
               IComponent::OnMount(context);
               for (auto& child : this->_children) child->OnMount(context);
          }
          void OnPaint(win32::HDC hDeviceContext) override
          {
               for (auto& child : this->_children)
               {
                    int saved = win32::SaveDC(hDeviceContext);

                    auto x = child->GetX();
                    auto y = child->GetY();
                    auto width = child->GetWidth();
                    auto height = child->GetHeight();

                    win32::IntersectClipRect(hDeviceContext, x, y, width + x, height + y);
                    win32::SetViewportOrgEx(hDeviceContext, x, y, nullptr);
                    child->OnPaint(hDeviceContext);

                    win32::RestoreDC(hDeviceContext, saved);
               }
          }
          void OnMouseDown(MouseButton button, std::size_t x, std::size_t y) override
          {
               for (auto& child : this->_children)
               {
                    if (x >= child->GetX() && y >= child->GetY() && x < (child->GetX() + child->GetWidth()) &&
                        y < (child->GetY() + child->GetHeight()))
                         child->OnMouseDown(button, x, y);
               }
          }
          void OnMouseUp(MouseButton button, std::size_t x, std::size_t y) override
          {
               for (auto& child : this->_children)
               {
                    if (x >= child->GetX() && y >= child->GetY() && x < (child->GetX() + child->GetWidth()) &&
                        y < (child->GetY() + child->GetHeight()))
                         child->OnMouseUp(button, x, y);
               }
          }

     private:
          std::vector<ComponentPointer> _children;
     };

     [[nodiscard]] std::vector<win32::String> IComponent::GetPath(void) const noexcept
     {
          std::vector<win32::String> path{};
          if (this->_parentRef != nullptr) path.append_range(this->_parentRef->GetPath());
          path.emplace_back(this->_id);
          return path;
     }
     [[nodiscard]] std::vector<std::string> IComponent::GetPathUTF8(void) const noexcept
     {
          std::vector<std::string> path{};
          if (this->_parentRef != nullptr) path.append_range(this->_parentRef->GetPathUTF8());
          path.emplace_back(win32::ToUTF8(this->_id));
          return path;
     }
     void IComponent::OnInvalidate(void)
     {
          if (this->_parentRef == nullptr) return;

          this->_parentRef->OnInvalidate();
     }
} // namespace ui
