/**
 * @file Node.h
 * @author Ashley low
 * @brief Base Node class for Behaviour Tree
 * @date October 1, 2025
 * 
 */
#pragma once
#include "System/Blackboard.h"

/**
 * @brief Status enum for node execution results
 * 
 */
enum class Status {
	Success,
	Failure,
	Running
};

/**
 * @brief Base class for all nodes in the behaviour tree
 * 
 */
struct Node {
	Node(const std::string& name = "") : name(name) {}
	virtual Status tick(Blackboard& bb, int depth = 0) = 0;
	virtual ~Node() = default;
	std::string name;
};