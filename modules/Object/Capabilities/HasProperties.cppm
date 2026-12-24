export module Lattice.Object.Capabilities.HasProperties;

export import std;

export import Lattice.Object.Capabilities.ICapability;
export import Lattice.Object.Properties.IProperty;

export namespace Lattice::Object::Capabilities {
    /**
     * @brief Provides the capability for inheriting Objects to propogate
     * properties.
     */
    class HasProperties : public ICapability {
        public:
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
            virtual ~HasProperties() = default;

            inline auto MergePublic(const std::shared_ptr<HasProperties> &other) -> void {
                for (const auto &[index, type] : other->m_propertyStore.Public) {
                    if (m_propertyStore.Public.contains(index)) {
                        m_propertyStore.Public.at(index).insert_range(type);
                    } else {
                        m_propertyStore.Public.insert({index, type});
                    }
                }
            }

            inline auto MergePrivate(const std::shared_ptr<HasProperties> &other) -> void {
                for (const auto &[index, type] : other->m_propertyStore.Public) {
                    if (m_propertyStore.Private.contains(index)) {
                        m_propertyStore.Private.at(index).insert_range(type);
                    } else {
                        m_propertyStore.Private.insert({index, type});
                    }
                }
            }

            /**
             * @brief Gets a Public Property if it exists within the Property store.
             *
             * @tparam `T` A sub-class of IProperty.
             *
             * @return A std::shared_ptr to the Property if it exists, std::nullopt if it doesn't.
             */
            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto GetPublicProperty() const -> std::unordered_set<std::shared_ptr<T>, DerefHash, DerefEq> {
                try {
                    return m_propertyStore.Public.at(typeid(T));
                } catch ([[ maybe_unused ]] const std::out_of_range &err) {
                    return {};
                }
            }

            /**
             * @brief Checks if a Public Property exists within the Property store.
             *
             * @tparam `T` A sub-class of IProperty.
             *
             * @return true if the Property exists, false otherwise.
             */
            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto HasPublicProperty() const -> bool {
                return m_propertyStore.Public.contains(typeid(T));
            }

            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto AddPublicProperty(std::shared_ptr<T> property) -> void {
                if (HasPublicProperty<T>())
                    m_propertyStore.Public.at(typeid(T)).insert(property);
                else
                    m_propertyStore.Public[typeid(T)] = {property};
            }

        protected:
            /**
             * @brief Gets a Private Property if it exists within the Property store.
             *
             * @tparam `T` A sub-class of IProperty.
             *
             * @return A std::shared_ptr to the Property if it exists, std::nullopt if it doesn't.
             */
            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto GetPrivateProperty() const -> std::unordered_set<std::shared_ptr<T>, DerefHash, DerefEq> {
                try {
                    return m_propertyStore.Private.at(typeid(T));
                } catch ([[ maybe_unused ]] const std::out_of_range &err) {
                    return {};
                }
            }

            /**
             * @brief Checks if a Private Property exists within the Property store.
             *
             * @tparam `T` A sub-class of IProperty.
             *
             * @return true if the Property exists, false otherwise.
             */
            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto HasPrivateProperty() const -> bool {
                return m_propertyStore.Private.contains(typeid(T));
            }

            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto AddPrivateProperty(std::shared_ptr<T> property) -> void {
                if (HasPrivateProperty<T>())
                    m_propertyStore.Private.at(typeid(T)).insert(property);
                else
                    m_propertyStore.Private[typeid(T)] = {property};
            }

            /**
             * @brief Checks if a Property exists within the Property store.
             *
             * @tparam `T` A sub-class of IProperty.
             *
             * @return true if the Property exists, false otherwise.
             */
            template <typename T> requires std::is_base_of_v<Properties::IProperty, T>
            inline auto HasProperty() const -> bool {
                return m_propertyStore.Public.contains(typeid(T)) || m_propertyStore.Private.contains(typeid(T));
            }

        private:
            struct PropertyStore {
                std::map<std::type_index, std::unordered_set<std::shared_ptr<Properties::IProperty>, DerefHash, DerefEq>> Public;
                std::map<std::type_index, std::unordered_set<std::shared_ptr<Properties::IProperty>, DerefHash, DerefEq>> Private;
            } m_propertyStore;
    };
}  // export namespace Lattice::Object::Capabilities
