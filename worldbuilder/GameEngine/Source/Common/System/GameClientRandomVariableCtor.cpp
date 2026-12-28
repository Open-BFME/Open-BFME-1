// cl:
// The editor's GameClientRandomVariable default constructor (0x000249C2): type 0, then
// both bounds 0.0f. The game's header defines it inline, so a file that includes that
// header can only emit it next to a caller; this view defines it out of line instead.
class GameClientRandomVariable {
public:
    GameClientRandomVariable();

    int distribution;
    float minimum;
    float maximum;
};

GameClientRandomVariable::GameClientRandomVariable()
{
    distribution = 0;
    minimum = 0.0f;
    maximum = 0.0f;
}
