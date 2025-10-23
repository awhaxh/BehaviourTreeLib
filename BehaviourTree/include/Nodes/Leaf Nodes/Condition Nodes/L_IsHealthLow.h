/**
 * @file L_IsHealthLow.h
 * @author Ashley low
 * @brief Leaf condition node checking if player's health is below threshold
 * @date October 1, 2025
 * 
 */
#pragma once

class L_IsHealthLow : public Node {
public:
    L_IsHealthLow() { name = "L_IsHealthLow"; }

    /**
     * @brief Tick the low-health condition
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Success if health is below 50, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

		// Check if player's health is below 50
        auto healthOpt = bb.get<int>(BlackboardKey::PlayerHealth);
        bool low = (healthOpt && *healthOpt < 50);
        std::cout << indent << "[Result] " << name << " -> " << (low ? "SUCCESS" : "FAILURE") << "\n";
        return low ? Status::Success : Status::Failure;
    }
};
