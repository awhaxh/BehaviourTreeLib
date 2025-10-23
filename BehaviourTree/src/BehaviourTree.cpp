/**
 * @file BehaviourTree.cpp
 * @author Ashley low
 * @brief Main simulation file demonstrating the Behaviour Tree library in action.
 * @date October 1, 2025
 * 
 */

#include "BehaviourTree.h"

using std::cout;
using std::endl;
using std::move;
using std::make_unique;

// ---------------------------
// FACTORY FUNCTIONS
// ---------------------------

/**
 * @brief Create a Player object
 * 
 * @return Agent 
 */
Agent createPlayer() {
    auto playerRoot = std::make_unique<Selector>("PlayerRoot");

    // Retreat sequence
    auto retreatSeq = std::make_unique<Sequence>("RetreatSequence");
    retreatSeq->addChild(std::make_unique<L_IsHealthLow>());
    retreatSeq->addChild(std::make_unique<L_Retreat>());
    playerRoot->addChild(move(retreatSeq));

    // Heal sequence
    auto healSeq = std::make_unique<Sequence>("HealSequence");
    healSeq->addChild(std::make_unique<L_NeedsHealing>());
    healSeq->addChild(std::make_unique<L_Heal>());
    playerRoot->addChild(move(healSeq));

    // Attack sequence 
    auto attackSeq = std::make_unique<Sequence>("AttackSequence");
    attackSeq->addChild(std::make_unique<L_Attack>());
    playerRoot->addChild(move(attackSeq));

    // Construct Agent with name and tree
    Agent player("player", std::move(playerRoot));

    // Initialize blackboard values via accessor
    Blackboard& pbb = player.getBlackboard();
    pbb.set<int>(BlackboardKey::PlayerHealth, 100);
    pbb.set<int>(BlackboardKey::EnemyCount, 5);
    pbb.set<std::string>(BlackboardKey::Name, std::string("player"));
    pbb.set<bool>(BlackboardKey::IsRetreating, false);
    pbb.set<bool>(BlackboardKey::PlayerNear, true);

    return player;
}

/**
 * @brief Create a Enemy object
 * 
 * @return Agent 
 */
Agent createEnemy() {
    auto enemyRoot = std::make_unique<Selector>("EnemyRoot");

    // Attack if player is near
    auto attackSeqEnemy = std::make_unique<Sequence>("AttackSeq");
    attackSeqEnemy->addChild(std::make_unique<L_IsPlayerNear>());
    attackSeqEnemy->addChild(std::make_unique<L_Attack>());
    enemyRoot->addChild(std::move(attackSeqEnemy));

    // Patrol if NOT near player
    auto notNearPlayer = std::make_unique<D_Inverter>(
        std::make_unique<L_IsPlayerNear>(),
        "NotPlayerNear"
    );

    auto patrolIfNotNear = std::make_unique<Sequence>("PatrolIfNotNear");
    patrolIfNotNear->addChild(std::move(notNearPlayer));
    patrolIfNotNear->addChild(std::make_unique<L_Patrol>());

    enemyRoot->addChild(std::move(patrolIfNotNear));

    Agent enemy("enemy", std::move(enemyRoot));

    Blackboard& ebb = enemy.getBlackboard();
    ebb.set<std::string>(BlackboardKey::Name, std::string("enemy"));
    ebb.set<int>(BlackboardKey::EnemyCount, 5);
    ebb.set<bool>(BlackboardKey::PlayerNear, true);

    return enemy;
}

// ---------------------------
// MAIN
// ---------------------------

int main() {
    Agent player = createPlayer();
    Agent enemy = createEnemy();

    for (int i = 0; i < 20; ++i) {
        cout << "\n=== TICK " << i + 1 << " ===\n";

        // Player tick
        player.tick();

        // Read player's blackboard values safely
        Blackboard& pbb = player.getBlackboard();
        bool pRetreating = pbb.get<bool>(BlackboardKey::IsRetreating).value_or(false);
        int enemiesLeft = pbb.get<int>(BlackboardKey::EnemyCount).value_or(0);
        int playerHP = pbb.get<int>(BlackboardKey::PlayerHealth).value_or(0);

        // Sync relevant info to enemy's blackboard
        Blackboard& ebb = enemy.getBlackboard();
        ebb.set<int>(BlackboardKey::EnemyCount, enemiesLeft);
        ebb.set<int>(BlackboardKey::PlayerHealth, playerHP);
        ebb.set<bool>(BlackboardKey::PlayerNear, !pRetreating);

        // Enemy tick 
        enemy.tick();

        // Sync any changes to player health back to player
        int updatedPlayerHP = ebb.get<int>(BlackboardKey::PlayerHealth).value_or(playerHP);
        pbb.set<int>(BlackboardKey::PlayerHealth, updatedPlayerHP);

        cout << "[Status] Player HP=" << updatedPlayerHP
            << " | Enemies left=" << enemiesLeft << "\n";

        if (enemiesLeft <= 0) {
            cout << "All enemies defeated!\n";
            break;
        }
    }

    cout << "\n[Simulation Ended]\n";
    return 0;
}
