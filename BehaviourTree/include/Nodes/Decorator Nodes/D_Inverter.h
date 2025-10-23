/**
 * @file D_Inverter.h
 * @author Ashley low
 * @brief Decorator node that inverts the result of its child node
 * @date October 1, 2025
 *
 * The Inverter decorator runs its child node and reverses the result:
 * - Success becomes Failure
 * - Failure becomes Success
 * - Running remains Running
 */
#pragma once

class D_Inverter : public Node {
public:
    D_Inverter(std::unique_ptr<Node> childNode, const std::string& name = "D_Inverter")
        : Node(name), child(std::move(childNode)) {
    }

    /**
     * @brief Tick the inverter node
     *
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the behavior tree for indentation/logging
     * @return Status Inverted result of the child node
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick Decorator] " << name << "\n";

        // Run child
        Status result = child->tick(bb, depth + 1);

        // Invert the result
        Status inverted;
        if (result == Status::Success) inverted = Status::Failure;
        else if (result == Status::Failure) inverted = Status::Success;
        else inverted = Status::Running;

        std::cout << indent << "[Result Decorator] " << name
            << " inverted " << toString(result)
            << " -> " << toString(inverted) << "\n";

        return inverted;
    }

private:
    std::unique_ptr<Node> child;

	// Helper to convert Status to string
    std::string toString(Status s) {
        switch (s) {
        case Status::Success: return "SUCCESS";
        case Status::Failure: return "FAILURE";
        case Status::Running: return "RUNNING";
        }
        return "UNKNOWN";
    }
};
