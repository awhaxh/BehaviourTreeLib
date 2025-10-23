/**
 * @file Blackboard.h
 * @author Ashley low
 * @brief Blackboard implementation for storing agent state as key-value pairs
 * @date October 1, 2025
 * 
 * The Blackboard is a shared storage used by behavior tree nodes to read and
 * write agent-specific state such as health, retreating status, and enemy count.
 */
#pragma once

/**
 * @brief  Enum for Blackboard keys
 * 
 */
enum class BlackboardKey {
    Name,
    PlayerHealth,
    EnemyCount,
    IsRetreating,
    PlayerNear,
};

/**
 * @brief  Hash function for BlackboardKey enum
 * 
 */
struct BlackboardKeyHash {
    std::size_t operator()(BlackboardKey k) const noexcept {
        return static_cast<std::size_t>(k);
    }
};

/**
 * @brief  Blackboard class for storing key-value pairs
 * 
 */
class Blackboard {
public:
	// Set a value in the blackboard
    template <typename T>
    void set(BlackboardKey key, const T& value) {
        data[key] = std::any(value);
    }

	// Get a value from the blackboard
    template <typename T>
    std::optional<T> get(BlackboardKey key) const {
        auto it = data.find(key);
        if (it == data.end()) return std::nullopt;
        try {
            return std::any_cast<T>(it->second);
        }
        catch (const std::bad_any_cast&) {
            return std::nullopt;
        }
    }

	// Check if a key exists in the blackboard
    bool has(BlackboardKey key) const {
        return data.find(key) != data.end();
    }

	// Remove a key from the blackboard
    void remove(BlackboardKey key) {
        data.erase(key);
    }

private:
    std::unordered_map<BlackboardKey, std::any, BlackboardKeyHash> data;
};
