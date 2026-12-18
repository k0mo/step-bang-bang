#include "Enemy.hpp"

class TankEnemy : public Enemy  {

   explicit TankEnemy(int lane) : Enemy(2, lane) {}
   void Advance() override;
   void Update(int step) override;
   void Draw(Vector2 center) const override;
};
