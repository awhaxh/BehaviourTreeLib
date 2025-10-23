/**
 * @file L_IsPlayerNear.h
 * @author Ashley low
 * @brief Leaf condition node checking if player is near
 * @date October 1, 2025
 * 
 */
#pragma once

class L_IsPlayerNear : public Node {
public:
    L_IsPlayerNear() { name = "L_IsPlayerNear"; }

    /**
     * @brief Tick the player-near condition
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Success if the player is near, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

		// Check if player is near
        auto nearOpt = bb.get<bool>(BlackboardKey::PlayerNear);
        bool near = nearOpt.value_or(false);
        std::cout << indent << "[Result] " << name << " -> " << (near ? "SUCCESS" : "FAILURE") << "\n";
        return near ? Status::Success : Status::Failure;
    }
};
