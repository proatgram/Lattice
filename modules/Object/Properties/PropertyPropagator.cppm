export module Lattice.Object.Properties.PropertyPropagator;

export import Lattice.Object.DependencyGraph;

export import std;

export namespace Lattice::Object::Properties {
    class PropertyPropagator {
        public:
            static auto GetInstance() -> std::shared_ptr<PropertyPropagator>;

            auto PropagateAll(const std::shared_ptr<const DependencyGraph> &dependencyGraph) const -> void;

        private:
            auto PropagateOne(const std::shared_ptr<DependencyGraph::DependencyNode> &node) const -> void;
    };
}
