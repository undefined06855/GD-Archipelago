#pragma once

class Item {
public:
    Item(int id);
    static Item itemForID(int id);

    int m_id;
};

class LevelUnlockItem : public Item {
public:
    LevelUnlockItem(int id);

    int m_levelID;
};


