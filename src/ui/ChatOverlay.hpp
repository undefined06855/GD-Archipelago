#pragma once

namespace ap {

class ChatOverlay : public cocos2d::CCNode {
public:
    static ChatOverlay* create();
    bool init();
    void addToOverlay();
};

}
