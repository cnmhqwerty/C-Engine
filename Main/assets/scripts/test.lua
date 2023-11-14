{
	Start = function(self)
		self.x, self.y = get_object_position( self._name )
	end,
	
	Update = function(self, dt)
		dx = 0
		dy = 0
		speed = 30

		if get_key_down("left") then
			dx = dx - speed * dt
		end
		if get_key_down("right") then
			dx = dx + speed * dt
		end
		if get_key_down("up") then
			dy = dx - speed * dt
		end
		if get_key_down("down") then
			dy = dx + speed * dt
		end

		self.x = self.x + dx
		self.y = self.y + dy
		set_object_position( self._name, self.x, self.y)
        print(self.x, self.y)
    end
}