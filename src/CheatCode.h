#ifndef CHEATCODE_H
#define CHEATCODE_H

class Input;

// Detects the key sequence O - O - P - S.
class CheatCode
{
private:
    int matched;
    int timeout;

public:
    CheatCode() : matched(0), timeout(0) {}
    bool update(const Input& input);   // true on the frame the code is completed
};

#endif
