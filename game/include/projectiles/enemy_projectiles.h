#include "projectiles/projectile.h"


class basic_bullet : public projectile_data
{
private:
    Vector2 direction;
public:
    basic_bullet(Texture2D texture,int damage, int speed,Vector2 size,Vector2 direction);
    
    //void Update(projectile_instance_data * data);
};


