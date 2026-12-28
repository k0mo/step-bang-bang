#include "Enemy.hpp"

class NormalEnemy : public Enemy {
public:
   explicit NormalEnemy(int lane) : Enemy(1, lane, 100) {}
   void Update(int step) override;
   void Draw(Vector2 center) const override;

};
