/**
 * @file L_Patrol.h
 * @author Ashley low
 * @brief Leaf action node for patrolling
 * @date October 1, 2025
 * 
 * Patrols when there are enemies present and player is not near.
 */
#pragma once

class L_Patrol : public Node {
public:
    L_Patrol() { name = "L_Patrol"; }

    /**
	 * @brief Attempt patrolling 
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Running if enemies are present, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

        // Get number of enemies from blackboard
        auto enemiesOpt = bb.get<int>(BlackboardKey::EnemyCount);
        if (enemiesOpt && *enemiesOpt > 0) {
            std::cout << indent << "Patrolling... (enemies present)\n";
            std::cout << indent << "[Result] " << name << " -> RUNNING\n";
            return Status::Running;
        }

        // No enemies to patrol around
        std::cout << indent << "[Result] " << name << " -> FAILURE\n";
        return Status::Failure;
    }
};
