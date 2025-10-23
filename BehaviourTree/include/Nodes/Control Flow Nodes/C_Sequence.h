/**
 * @file C_Sequence.h
 * @author Ashley low
 * @brief Composite node that ticks children until one fails or is running
 * @date October 1, 2025
 * 
 * A Sequence node ticks each child in order until one returns Failure or Running.
 * It only returns Success if all children succeed.
 */
#pragma once

class Sequence : public Composite {
public:
    Sequence(const std::string& n = "Sequence") { name = n; }

    /**
     * @brief Tick the sequence node
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for indentation/logging
     * @return Status::Success if all children succeed,
     *         Status::Running if any child is running,
     *         Status::Failure if any child fails
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick Sequence] " << name << "\n";

        // Tick each child
        for (auto& child : children) {
            Status status = child->tick(bb, depth + 1);
            if (status == Status::Failure || status == Status::Running) {
                std::cout << indent << "[Result Sequence] " << name << " -> "
                    << (status == Status::Failure ? "FAILURE" : "RUNNING") << "\n";
                return status;
            }
        }

        std::cout << indent << "[Result Sequence] " << name << " -> SUCCESS\n";
        return Status::Success;
    }
};
