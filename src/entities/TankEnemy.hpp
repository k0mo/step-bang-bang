#include "Enemy.hpp"

class TankEnemy : public Enemy  {
public:
   explicit TankEnemy(int lane) : Enemy(2, lane) {}
   void Update(int step) override;
   void Draw(Vector2 center) const override;
};
