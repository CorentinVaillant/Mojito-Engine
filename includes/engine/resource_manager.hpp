#pragma once

#include <memory>
#include <string>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>

namespace mjt {

using ResourceId = std::string;

class IResource {
public:
  virtual ~IResource() = default;
};

template <typename T> using ResourceHandle = std::shared_ptr<T>;

class ResourceManager {
  //== Attributs ==//
private:
  using ResourceMap =
      std::unordered_map<ResourceId, std::shared_ptr<IResource>>;

  std::unordered_map<std::type_index, ResourceMap> resources;

  //== Methods ==//
public:
  ///@brief load a resource, replace an existing one
  template <typename T, typename... Args>
  auto load(const ResourceId& id, Args&&... args) -> ResourceHandle<T> {
    static_assert(std::is_convertible_v<T*, IResource*>,
                  "T must publicly derive from IResource");
    static_assert(std::is_constructible_v<T, Args&&...>,
                  "T must be constructible with the passed args");

    auto resource = std::make_shared<T>(std::forward<Args>(args)...);
    resources[typeid(T)][id] = resource;
    return resource;
  }

  template <typename T>
  auto get(const ResourceId& id) const -> ResourceHandle<T> {
    static_assert(std::is_convertible_v<T*, IResource*>,
                  "T must publicly derive from IResource");

    const auto type_it = resources.find(typeid(T));
    if (type_it == resources.end())
      return nullptr;

    const auto it = type_it->second.find(id);
    if (it == type_it->second.end())
      return nullptr;

    return std::static_pointer_cast<T>(it->second);
  }

  template <typename T> auto unload(const ResourceId& id) -> bool {
    static_assert(std::is_convertible_v<T*, IResource*>,
                  "T must publicly derive from IResource");

    const auto type_it = resources.find(typeid(T));
    return type_it != resources.end() && type_it->second.erase(id) > 0;
  }

  auto unload_all() -> void { resources.clear(); }
};

} // namespace mjt