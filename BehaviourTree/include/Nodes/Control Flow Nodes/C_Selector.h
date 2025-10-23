/**
 * @file C_Selector.h
 * @author Ashley low
 * @brief Composite node that ticks children until one succeeds or is running
 * @date October 1, 2025
 * 
 * A Selector node is a control flow node in a behavior tree that
 * attempts each child node in order until one returns Success or Running.
 * If all children fail, it returns Failure.
 */
#pragma once

class Selector : public Composite {
public:
    Selector(const std::string& n = "Selector") { name = n; }

    /**
     * @brief Tick the selector node
     * 
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for indentation/logging
     * @return Status::Success if any child succeeds,
     *         Status::Running if any child is running,
     *         Status::Failure if all children fail
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick Selector] " << name << "\n";
        
        // Tick each child
        for (auto& child : children) {
            Status status = child->tick(bb, depth + 1);
            if (status == Status::Success || status == Status::Running) {
                std::cout << indent << "[Result Selector] " << name << " -> "
                    << (status == Status::Success ? "SUCCESS" : "RUNNING") << "\n";
                return status;
            }
        }

        std::cout << indent << "[Result Selector] " << name << " -> FAILURE\n";
        return Status::Failure;
    }
};
