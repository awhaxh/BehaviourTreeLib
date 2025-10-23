/**
 * @file Composite.h
 * @author Ashley low
 * @brief  Base Composite class for Behaviour Tree
 * @date October 1, 2025
 * 
 */
#pragma once

/**
 * @brief Composite node that can have multiple child nodes
 * 
 */
class Composite : public Node {
public:
    /**
     * @brief Add a child node to the composite
     * 
     * @param child Unique pointer to the child node
     */
    void addChild(std::unique_ptr<Node> child) {
        children.push_back(std::move(child));
    }

protected:
    std::vector<std::unique_ptr<Node>> children;
};