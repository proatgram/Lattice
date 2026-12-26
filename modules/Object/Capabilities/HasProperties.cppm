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

            /**
             * @brief Merges the public properties of an object into the public propagatable
             * properties of this one.
             *
             * @param[in] other The other object.
             */
            inline auto MergePublic(const std::shared_ptr<HasProperties> &other) -> void {
                for (const auto &[index, type] : other->m_propertyStore.Public) {
                    if (m_propertyStore.Public.contains(index)) {
                        m_propertyStore.Public.at(index).insert_range(type);
                    } else {
                        m_propertyStore.Public.insert({index, type});
                    }
                }
            }

            /**
             * @brief Merges the public properties of an object into the private properties
             * of this one.
             *
             * @param[in] other The other object.
             */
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
             * @param[in] propertyID The ID of the property.
             *
             * @return A set to the Property if it exists, empty if doesn't exist.
             */
            inline auto GetPublicProperty(const std::string &propertyID) const -> std::unordered_set<std::shared_ptr<Properties::IProperty>, DerefHash, DerefEq> {
                try {
                    return m_propertyStore.Public.at(propertyID);
                } catch ([[ maybe_unused ]] const std::out_of_range &err) {
                    return {};
                }
            }

            /**
             * @brief Checks if a Public Property exists within the Property store.
             *
             * @param[in] propertyID The ID of the property.
             *
             * @return true if the Property exists, false otherwise.
             */
            inline auto HasPublicProperty(const std::string &propertyID) const -> bool {
                return m_propertyStore.Public.contains(propertyID);
            }

            /**
             * @brief Adds a Property to the Public section
             *
             * @param[in] propertyID The ID of the property.
             *
             * @param[in] property The property to add.
             */
            inline auto AddPublicProperty(const std::string &propertyID, std::shared_ptr<Properties::IProperty> property) -> void {
                if (HasPublicProperty(propertyID))
                    m_propertyStore.Public.at(propertyID).insert(property);
                else
                    m_propertyStore.Public[propertyID] = {property};
            }

        protected:
            /**
             * @brief Gets a Private Property if it exists within the Property store.
             *
             * @param[in] propertyID The ID of the property.
             *
             * @return A set to the Property if it exists, empty if doesn't exist.
             */
            inline auto GetPrivateProperty(const std::string &propertyID) const -> std::unordered_set<std::shared_ptr<Properties::IProperty>, DerefHash, DerefEq> {
                try {
                    return m_propertyStore.Private.at(propertyID);
                } catch ([[ maybe_unused ]] const std::out_of_range &err) {
                    return {};
                }
            }

            /**
             * @brief Checks if a Private Property exists within the Property store.
             *
             * @param[in] propertyID The ID of the property.
             *
             * @return true if the Property exists, false otherwise.
             */
            inline auto HasPrivateProperty(const std::string &propertyID) const -> bool {
                return m_propertyStore.Private.contains(propertyID);
            }

            /**
             * @brief Adds a Property to the Private section
             *
             * @param[in] propertyID The ID of the property.
             *
             * @param[in] property The property to add.
             */
            inline auto AddPrivateProperty(const std::string &propertyID, std::shared_ptr<Properties::IProperty> property) -> void {
                if (HasPrivateProperty(propertyID))
                    m_propertyStore.Private.at(propertyID).insert(property);
                else
                    m_propertyStore.Private[propertyID] = {property};
            }

            /**
             * @brief Checks if a Property exists within the Property store.
             *
             * @param[in] propertyID The ID of the property.
             *
             * @return true if the Property exists, false otherwise.
             */
            inline auto HasProperty(const std::string &propertyID) const -> bool {
                return m_propertyStore.Public.contains(propertyID) || m_propertyStore.Private.contains(propertyID);
            }

        private:
            struct PropertyStore {
                std::map<std::string, std::unordered_set<std::shared_ptr<Properties::IProperty>, DerefHash, DerefEq>> Public;
                std::map<std::string, std::unordered_set<std::shared_ptr<Properties::IProperty>, DerefHash, DerefEq>> Private;
            } m_propertyStore;
    };
}  // export namespace Lattice::Object::Capabilities
