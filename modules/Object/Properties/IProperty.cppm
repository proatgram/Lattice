export module Lattice.Object.Properties.IProperty;

export import std;

export namespace Lattice::Object::Properties {
    /**
     * @brief Represents a property that can be propogated up from
     * different objects.
     */
    class IProperty {
        public:
            IProperty() = default;
            virtual ~IProperty() = default;

            virtual auto operator==(const IProperty &other) const -> bool = 0;

            virtual auto constexpr GetID() const -> std::string = 0;

        protected:
            virtual auto CreateHash() const -> std::size_t = 0;

            friend class std::hash<IProperty>;
    };

}  // export namespace Lattice::Object::Properties
export template<>
class std::hash<Lattice::Object::Properties::IProperty> {
    public:
        static inline constexpr auto operator()(const Lattice::Object::Properties::IProperty &property) noexcept -> std::size_t {
            return property.CreateHash();
        }
};
