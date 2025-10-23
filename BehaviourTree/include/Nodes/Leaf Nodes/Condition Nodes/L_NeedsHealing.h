/**
 * @file L_NeedsHealing.h
 * @author Ashley low
 * @brief Leaf condition node checking if player needs healing
 * @date October 1, 2025
 * 
 */
#pragma once

class L_NeedsHealing : public Node {
public:
    L_NeedsHealing() { name = "L_NeedsHealing"; }

    /**
     * @brief Tick the needs-healing condition
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Success if healing is needed, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

        // Check player's health
        auto healthOpt = bb.get<int>(BlackboardKey::PlayerHealth);
        bool needsHealing = (healthOpt && *healthOpt < 80);
        std::cout << indent << "[Result] " << name << " -> "<< (needsHealing ? "SUCCESS" : "FAILURE") << "\n";
        return needsHealing ? Status::Success : Status::Failure;
    }
};
