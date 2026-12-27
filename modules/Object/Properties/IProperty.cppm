export module Lattice.Object.Properties.IProperty;

export import std;

import Lattice.Logger.TextLogger;

export namespace Lattice::Object::Properties {
    /**
     * @brief Represents a property that can be propogated up from
     * different objects.
     */
    class IProperty {
        public:
            class IPropertyItem {
                friend class std::hash<IPropertyItem>;
                public:
                    virtual ~IPropertyItem() = default;
                    virtual auto operator==(const std::shared_ptr<IPropertyItem> &item) const -> bool = 0;
                protected:
                    virtual auto Hash() const -> std::size_t = 0;
            };

            IProperty() = default;
            virtual ~IProperty() = default;

            inline friend auto operator+=(const std::shared_ptr<IProperty> &lhs, const std::shared_ptr<IProperty> &rhs) -> std::shared_ptr<IProperty> {
                if (auto err = lhs->Merge(rhs); !err.has_value()) {
                    if (auto textLogger = std::dynamic_pointer_cast<Logger::TextLogger>(Logger::ILogger::GetDefault()); textLogger) {
                        textLogger->Debug(std::format("Couldn't merge properties. Reason given: {}", err.error()));
                    }
                }

                return lhs;
            }

            virtual auto constexpr GetID() const -> std::string = 0;
            
            virtual auto Merge(const std::shared_ptr<IProperty> &property) -> std::expected<void, std::string> = 0;

        protected:
            struct DerefHash {
                template <typename T>
                auto operator()(const std::shared_ptr<T> &obj) const -> std::size_t {
                    return std::hash<T>()(*obj);
                }
            };
            struct DerefEq {
                template <typename T>
                auto operator()(const std::shared_ptr<T> &lhs, const std::shared_ptr<T> &rhs) const -> bool {
                    return *lhs == *rhs;
                }
            };

            std::unordered_set<std::shared_ptr<IPropertyItem>, DerefHash, DerefEq> p_items;
    };

}  // export namespace Lattice::Object::Properties

export template<>
class ::std::hash<Lattice::Object::Properties::IProperty::IPropertyItem> {
    public:
        static inline constexpr auto operator()(const Lattice::Object::Properties::IProperty::IPropertyItem &propertyItem) noexcept -> std::size_t {
            return propertyItem.Hash();
        }
};

