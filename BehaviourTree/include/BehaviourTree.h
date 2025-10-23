/**
 * @file BehaviourTree.h
 * @author Ashley low
 * @brief Master header for the Behaviour Tree library, including all core interfaces.
 * @date October 1, 2025
 */
#pragma once

 // ------------------------------------------------------------------
 // 1. PRECOMPILED HEADERS/COMMON LIBRARIES 
 // These are standard libraries used frequently throughout the system.
 // ------------------------------------------------------------------
#include <iostream>
#include <unordered_map>
#include <string>
#include <any>
#include <optional>
#include <memory>
#include <utility> 
#include <vector>

// ------------------------------------------------------------------
// 2. CORE INTERFACES
// This section exposes the main classes to build a tree.
// ------------------------------------------------------------------
#include "Core/Node.h"
#include "Core/Composite.h"

#include "System/Blackboard.h"
#include "System/Agent.h"

// ------------------------------------------------------------------
// 3. CONCRETE NODE CLASSES		
// This section includes all ready-to-use Behaviour Tree node types.
// ------------------------------------------------------------------
#include "Nodes/Control Flow Nodes/C_Selector.h"
#include "Nodes/Control Flow Nodes/C_Sequence.h"

#include "Nodes/Decorator Nodes/D_Inverter.h"

#include "Nodes/Leaf Nodes/Action Nodes/L_Retreat.h"
#include "Nodes/Leaf Nodes/Action Nodes/L_Heal.h"
#include "Nodes/Leaf Nodes/Action Nodes/L_Patrol.h"
#include "Nodes/Leaf Nodes/Action Nodes/L_Attack.h"
#include "Nodes/Leaf Nodes/Condition Nodes/L_IsHealthLow.h"
#include "Nodes/Leaf Nodes/Condition Nodes/L_NeedsHealing.h"
#include "Nodes/Leaf Nodes/Condition Nodes/L_IsPlayerNear.h"
