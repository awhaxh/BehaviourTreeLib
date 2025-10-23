/**
 * @file L_Attack.h
 * @author Ashley low
 * @brief Leaf action node that performs an attack
 * @date October 1, 2025
 * 
 * Depending on the target, this node either attacks the player or enemies,
 * updating the Blackboard accordingly. Returns Success if attack occurs.
 */
#pragma once

class L_Attack : public Node {
public:
    L_Attack() { name = "L_Attack"; }

    /**
     * @brief Attempt an attack action
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Success if an attack occurred, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

        // Get player's health, fail if not found
        auto playerHealthOpt = bb.get<int>(BlackboardKey::PlayerHealth);
        if (!playerHealthOpt) {
            std::cout << indent << "Player health not found!\n";
            std::cout << indent << "[Result] " << name << " -> FAILURE\n";
            return Status::Failure;
        }

        // Check if agent is retreating
        auto isRetreating = bb.get<bool>(BlackboardKey::IsRetreating).value_or(false);

        // Get number of enemies (default 0)
        int enemyCount = bb.get<int>(BlackboardKey::EnemyCount).value_or(0);

        // Get target name, fail if not found
        auto targetNameOpt = bb.get<std::string>(BlackboardKey::Name);
        if (!targetNameOpt) {
            std::cout << indent << "Target name not found!\n";
            std::cout << indent << "[Result] " << name << " -> FAILURE\n";
            return Status::Failure;
        }

        Status result = Status::Failure;

        if (*targetNameOpt == "player") {
            // Player attacks an enemy if not retreating and enemies exist
            if (!isRetreating && enemyCount > 0) {
                std::cout << indent << "Player attacks an enemy! Enemy count -1\n";
                bb.set<int>(BlackboardKey::EnemyCount, enemyCount - 1);
                result = Status::Success;
            }
        }
        else if (*targetNameOpt == "enemy") {
            // Enemy attacks player if player has health
            if (*playerHealthOpt > 0) {
                int newHealth = std::max(0, *playerHealthOpt - 20);
                bb.set<int>(BlackboardKey::PlayerHealth, newHealth);
                std::cout << indent << "Enemy attacks player! -20 HP\n";
                result = Status::Success;
            }
        }

        // Log and return result
        std::cout << indent << "[Result] " << name << " -> "
            << (result == Status::Success ? "SUCCESS" :
                result == Status::Failure ? "FAILURE" : "RUNNING") << "\n";

        return result;
    }
};
