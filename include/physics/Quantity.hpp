template<int LengthDim, int TimeDim> 
class Quantity 
{
    private:
    const float m_value;

    public:
    Quantity(float val) : value(val) {};
    float getValue();
};