/**
 * @file L_Retreat.h
 * @author Ashley low
 * @brief Leaf action node for retreating
 * @date October 1, 2025
 * 
 * Sets the blackboard flag for retreating. Only executes if not already retreating.
 */
#pragma once

class L_Retreat : public Node {
public:
    L_Retreat() { name = "L_Retreat"; }

    /**
     * @brief Attempt retreat
     * @param bb Reference to the agent's blackboard
     * @param depth Depth in the tree for logging
     * @return Status::Success if the agent starts retreating, Status::Failure otherwise
     */
    Status tick(Blackboard& bb, int depth = 0) override {
        auto hasRetreatedOpt = bb.get<bool>(BlackboardKey::IsRetreating);

        std::string indent(depth * 2, ' ');
        std::cout << indent << "[Tick] " << name << "\n";

		// Not currently retreating, perform retreat
        if (!hasRetreatedOpt || !*hasRetreatedOpt) {
            bb.set<bool>(BlackboardKey::IsRetreating, true);
            std::cout << indent << "Retreating to safety!\n";
            std::cout << indent << "[Result] " << name << " -> SUCCESS\n";
            return Status::Success;
        }

        // Already retreating, cannot perform action
        std::cout << indent << "[Result] " << name << " -> FAILURE\n";
        return Status::Failure;
    }
};
