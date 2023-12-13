{
    bulletPrefab = "bullet_prefab",
    bulletImpulse = 10.0,
    angle = 0.0,
    speed = 100.0,
    dt = 1.0/60.0,
    turretRot = 0.0,
    turretName = nil,
    timer = 0.0,
    Start = function(self)
        self.x, self.y = get_object_position(self._name)
        self.turretName = get_child(self._name, 0)
        self.cooldown = 0
    end,

    Movement = function(self)
        forward = 0.0
        -- keyboard input
        if get_key_down("left") then
            self.angle = self.angle - 1
        end
        if get_key_down("right") then
            self.angle = self.angle + 1
        end
        if get_key_down("up") then
            forward = forward + self.speed * self.dt
        end
        if get_key_down("down") then
            forward = forward - self.speed * self.dt
        end
        if get_key_down("a") then
            self.turretRot = self.turretRot - 1
        end 
        if get_key_down("d") then
            self.turretRot = self.turretRot + 1
        end 

        -- controller input
        left, right = get_controller_axis("triggers")
        forward = forward + (right-left)*1.5;
        x, y = get_controller_axis("left")
        self.turretRot = self.turretRot + x*1.5
        x, y = get_controller_axis("right")
        self.angle = self.angle - x*1.5

        
        -- sort out the movement here
        radians = 3.1414926 / 180.0 
        xvec = math.cos(self.angle * radians )
        yvec = math.sin(self.angle * radians )
        self.x = self.x + xvec*forward
        self.y = self.y + yvec*forward
        set_object_position( self._name, self.x, self.y )
        set_object_rotation( self._name, self.angle )
        -- rotate the turret
        set_object_rotation( self.turretName, self.turretRot )
    end,

    Shoot = function(self)
        -- fire bullet
        if self.cooldown > 0 then
            self.cooldown = self.cooldown-1
        else
       
            if get_key_pressed("space") or get_controller_button("A") then
                new_object = spawn_object( self.bulletPrefab )
                -- calculate the position of the end of the gun
                absoluteAngle = self.angle + self.turretRot
                xEnd = self.x + 50*math.cos( absoluteAngle * radians )
                yEnd = self.y + 50*math.sin( absoluteAngle * radians )
                set_object_position( new_object, xEnd, yEnd )
                -- give it a kick
                impulseX = 2.0*math.cos( absoluteAngle * radians )
                impulseY = 2.0*math.sin( absoluteAngle * radians )
                add_impulse( new_object, impulseX, impulseY )
                play_sound("gunshot_sound")
                self.cooldown = 5
            end
        end
    end,

    Update = function(self)
        self.timer = self.timer + self.dt
        self:Movement()
        self:Shoot()
    end
}