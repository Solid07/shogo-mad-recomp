#pragma once
#include "BaseMenu.h"

class CEnemyMenu : public CBaseMenu {
public:
    DBOOL LoadAllSurfaces() override { return LoadSurfaces(); }
    void UnloadAllSurfaces() override { UnloadSurfaces(); }
    void Up() override;
    void Down() override;
    void Right() override { change(1); }
    void Left() override { change(-1); }
    void Return() override;
private:
    bool editable = false;
    void change(int delta);
    DBOOL LoadSurfaces() override;
    void UnloadSurfaces() override;
    void PostCalculateMenuDims() override;
};
