/**
 * @brief HTTP header container.
 *
 * Header names are matched case-insensitively, as required by HTTP.
 * Duplicate fields (for example multiple Set-Cookie headers) are kept
 * in insertion order instead of being collapsed into a single entry.
 */

#pragma once

#include <algorithm>
#include <cctype>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aonyx
{
namespace http
{
class headers
{
public:
    using entry = std::pair<std::string, std::string>;
    using container = std::vector<entry>;
    using iterator = container::iterator;
    using const_iterator = container::const_iterator;

    headers() = default;
    headers(std::initializer_list<entry> entries) : entries_(entries)
    {
    }

    static bool name_equal(std::string_view a, std::string_view b)
    {
        return a.size() == b.size() && std::equal(
                                           a.begin(),
                                           a.end(),
                                           b.begin(),
                                           [](char x, char y)
                                           {
                                               return std::tolower(static_cast<unsigned char>(x)) ==
                                                      std::tolower(static_cast<unsigned char>(y));
                                           }
                                       );
    }

    iterator find(std::string_view name)
    {
        return std::find_if(
            entries_.begin(), entries_.end(), [&](const entry& e) { return name_equal(e.first, name); }
        );
    }
    const_iterator find(std::string_view name) const
    {
        return std::find_if(
            entries_.begin(), entries_.end(), [&](const entry& e) { return name_equal(e.first, name); }
        );
    }
    bool contains(std::string_view name) const
    {
        return find(name) != entries_.end();
    }
    std::optional<std::string_view> get(std::string_view name) const
    {
        auto it = find(name);
        if (it == entries_.end())
            return std::nullopt;
        return std::string_view(it->second);
    }
    std::vector<std::string_view> get_all(std::string_view name) const
    {
        std::vector<std::string_view> result;
        for (const auto& e : entries_)
        {
            if (name_equal(e.first, name))
                result.push_back(e.second);
        }
        return result;
    }

    /// Append a field, keeping any existing fields with the same name.
    void emplace(std::string name, std::string value)
    {
        entries_.emplace_back(std::move(name), std::move(value));
    }
    void add(std::string name, std::string value)
    {
        emplace(std::move(name), std::move(value));
    }
    /// Replace every field with this name by a single field.
    void set(std::string name, std::string value)
    {
        erase(name);
        emplace(std::move(name), std::move(value));
    }
    std::size_t erase(std::string_view name)
    {
        auto it =
            std::remove_if(entries_.begin(), entries_.end(), [&](const entry& e) { return name_equal(e.first, name); });
        auto removed = static_cast<std::size_t>(entries_.end() - it);
        entries_.erase(it, entries_.end());
        return removed;
    }
    void clear()
    {
        entries_.clear();
    }

    /// Access the first field with this name, creating it when absent.
    std::string& operator[](std::string_view name)
    {
        auto it = find(name);
        if (it == entries_.end())
        {
            entries_.emplace_back(std::string(name), std::string{});
            return entries_.back().second;
        }
        return it->second;
    }

    iterator begin()
    {
        return entries_.begin();
    }
    iterator end()
    {
        return entries_.end();
    }
    const_iterator begin() const
    {
        return entries_.begin();
    }
    const_iterator end() const
    {
        return entries_.end();
    }
    std::size_t size() const
    {
        return entries_.size();
    }
    bool empty() const
    {
        return entries_.empty();
    }

private:
    container entries_;
};
} // namespace http
} // namespace aonyx
