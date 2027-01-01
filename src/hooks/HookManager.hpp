#pragma once

// the __apGameplayHooksAdded is so that a semicolon is required after
// im justifying use of Priority::Last here since these hooks will only be enabled sometimes when the user is in an AP
#define AP_MARK_GAMEPLAY_HOOKS() \
    static void onModify(auto& self) { \
        auto& hookManager = HookManager::get(); \
        for (auto& [name, hook] : self.m_hooks) { \
            hook->setPriority((int)geode::Priority::Last); \
            hookManager.addHook(hook); \
        } \
        __apForwardedOnModify(self); \
    } \
    static void __apForwardedOnModify(auto& self)

class HookManager {
public:
    static HookManager& get();

    std::vector<std::shared_ptr<geode::Hook>> m_hooks;
    std::unordered_map<geode::Hook*, bool> m_hookStates;

    void addHook(std::shared_ptr<geode::Hook> hook);
    void toggle(bool enabled);
};
