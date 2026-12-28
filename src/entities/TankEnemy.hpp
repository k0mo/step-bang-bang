#include "Enemy.hpp"
#include <raylib.h>

class TankEnemy : public Enemy  {
private:
   Color  damagedColor = {255, 200, 200, 200};

public:
   explicit TankEnemy(int lane) : Enemy(2, lane, 200) {}
   void Update(int step) override;
   void Draw(Vector2 center) const override;
};
