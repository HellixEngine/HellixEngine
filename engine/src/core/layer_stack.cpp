#include "engine/core/layer_stack.hpp"
#include <algorithm>

namespace hellix::core {

    LayerStack::LayerStack() = default;

    LayerStack::~LayerStack() {
        clear();
    }

    void LayerStack::clear() {
        for (Layer* layer : m_layers) {
            layer->onDetach();
            delete layer;
        }
        m_layers.clear();
        m_layerInsertIndex = 0;
    }

    void LayerStack::pushLayer(Layer* layer) {
        m_layers.emplace(m_layers.begin() + m_layerInsertIndex, layer);
        m_layerInsertIndex++;
        layer->onAttach();
    }

    void LayerStack::pushOverlay(Layer* overlay) {
        m_layers.emplace_back(overlay);
        overlay->onAttach();
    }

    void LayerStack::popLayer(Layer* layer) {
        auto it = std::find(m_layers.begin(), m_layers.begin() + m_layerInsertIndex, layer);
        if (it != m_layers.begin() + m_layerInsertIndex) {
            layer->onDetach();
            m_layers.erase(it);
            m_layerInsertIndex--;
        }
    }

    void LayerStack::popOverlay(Layer* overlay) {
        auto it = std::find(m_layers.begin() + m_layerInsertIndex, m_layers.end(), overlay);
        if (it != m_layers.end()) {
            overlay->onDetach();
            m_layers.erase(it);
        }
    }

}