/**
 * @file L_Heal.h
 * @author Ashley low
 * @brief Leaf action node for healing the player
 * @date October 1, 2025
 * 
 * Heals the player if they are retreating. Updates health and possibly
 * ends retreat if health is sufficient.
 */
#pragma once

class L_Heal : public Node {
public:
    L_Heal() { name = "L_Heal"; }

    /**
     * @brief Attempt healing
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Success if healed, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

        // Check if retreating
        auto retreatOpt = bb.get<bool>(BlackboardKey::IsRetreating);
        bool retreating = retreatOpt.value_or(false);

        // Get current health
        auto healthOpt = bb.get<int>(BlackboardKey::PlayerHealth);
        if (!healthOpt) {
            std::cout << indent << "Health not found!\n";
            std::cout << indent << "[Result] " << name << " -> FAILURE\n";
            return Status::Failure;
        }

        if (retreating) {
            // Heal player
            int newHealth = std::min(100, *healthOpt + 10);
            bb.set<int>(BlackboardKey::PlayerHealth, newHealth);
            std::cout << indent << "Healing! +10 HP -> " << newHealth << "\n";

            // Stop retreat if health is sufficient
            if (newHealth >= 80) {
                bb.set<bool>(BlackboardKey::IsRetreating, false);
                std::cout << indent << "Recovered enough, stopping retreat.\n";
            }

            std::cout << indent << "[Result] " << name << " -> SUCCESS\n";
            return Status::Success;
        }

        // No healing performed
        std::cout << indent << "[Result] " << name << " -> FAILURE\n";
        return Status::Failure;
    }
};
