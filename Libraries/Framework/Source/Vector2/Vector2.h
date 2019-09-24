namespace fw 
{
	struct Vector2
	{
	public:
		float x, y;
		Vector2(float x, float y);
        Vector2(const Vector2& v);
        Vector2();
    
        Vector2 operator=(const Vector2& v);
	};//Struct end
}//Namespace end