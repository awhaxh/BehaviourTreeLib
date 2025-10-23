/**
 * @file Agent.h
 * @author Ashley low
 * @brief Agent class
 * @date October 1, 2025
 * 
 * Represents an entity in the simulation with a behavior tree and a blackboard.
 * The agent can tick its behavior tree each simulation step, updating its
 * internal state accordingly.
 */
#pragma once
#include "BehaviourTree.h"

/**
 * @brief Agent class representing an entity with a behaviour tree
 * 
 */
class Agent {
public:
    Agent(std::string n, std::unique_ptr<Node> tree = nullptr)
        : name(std::move(n)), behaviorTree(std::move(tree)) {
    }

    /**
     * @brief Tick the agent's behaviour tree
     * 
     * Calls the tick function on the behaviour tree if it exists.
     * @return Status::Success if the behaviour tree ticked successfully
     * @return Status::Failure if the behaviour tree is not set
     */
    Status tick() {
        if (behaviorTree)
            return behaviorTree->tick(bb); 
        return Status::Failure;
    }

	// Accessor for the blackboard
    const Blackboard& getBlackboard() const { return bb; }
    Blackboard& getBlackboard() { return bb; }
    const std::string& getName() const { return name; }

private:
    std::unique_ptr<Node> behaviorTree;
    std::string name;
    Blackboard bb;
};
