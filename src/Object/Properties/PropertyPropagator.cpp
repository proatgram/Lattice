module Lattice.Object.Properties.PropertyPropagator;

import Lattice.Object.Capabilities.HasProperties;
import Lattice.Object.Capabilities.HasDependencies;

using namespace Lattice::Object::Properties;

auto PropertyPropagator::GetInstance() -> std::shared_ptr<PropertyPropagator> {
    static std::shared_ptr<PropertyPropagator> instance = std::make_shared<PropertyPropagator>();
    return instance;
}

auto PropertyPropagator::PropagateAll(const std::shared_ptr<const DependencyGraph> &dependencyGraph) const -> void {
    for (const auto &primaryLeaf : dependencyGraph->GetReady()) {
        PropagateOne(primaryLeaf);
    }
}

auto PropertyPropagator::PropagateOne(const std::shared_ptr<DependencyGraph::DependencyNode> &node) const -> void {
    if (node->dependents.empty())
        return;

    std::shared_ptr<Capabilities::HasProperties> nodeHasProperties = node->object->GetResolvedObject()->GetCapability<Capabilities::HasProperties>().value_or(nullptr);

    for (const auto &[dependent, visibility] : node->dependents) {
        std::shared_ptr<Capabilities::HasProperties> dependentHasProperties = dependent->object->GetResolvedObject()->GetCapability<Capabilities::HasProperties>().value_or(nullptr);
        if (nodeHasProperties && dependentHasProperties) {
            switch (visibility) {
                case std::to_underlying(Capabilities::HasDependencies::Dependency::Visibility::Public): {
                    dependentHasProperties->MergePublic(nodeHasProperties);
                    break;
                }
                case std::to_underlying(Capabilities::HasDependencies::Dependency::Visibility::Private): {
                    dependentHasProperties->MergePrivate(nodeHasProperties);
                    break;
                }

            };
        }
        PropagateOne(dependent);
    }
}
