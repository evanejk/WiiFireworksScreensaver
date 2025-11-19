    #ifdef __cplusplus
    extern "C" {
    #endif
    void loopAroundOutOfBoundsWorldObjects();
    int addNumbers(int a, int b);
    void beamBlocks(float fromX, float fromY, float fromZ, long long timeLongLong);
    //void special(int timePassed);
    void drawBeams();
    void drawBeamsSpecial();
    int loadBeams(int timePassed);
    int loadBeamsSpecial(int timePassed);
    char *get_static_string(long long currentTime);
    char *get_word_selection();
    void loadYstars();
    void drawY_Stars();
    void moveStarsBeamsSpecialEtc(float moveX, float moveY, float moveZ);
    void moveWordSelection(int amount);
    void updateWordFromIndex();
    void togglePause();
    bool paused();
    #ifdef __cplusplus
    }
    #endif
