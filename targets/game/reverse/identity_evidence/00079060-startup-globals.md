# Globals the startup path reads

Each one is referenced by a matched body that the start of the game reaches.
The bodies' DIR32 sites give the address; no unit defined the storage.

| Address | Size | Reader |
|---|---|---|
| 0x012F0760, 0x012F0764 | 4 each | ScriptEngine's constructor (0x00347E60) clears both |
| 0x012ED898 | 8 | the timeGetTime replacement (0x00105750) keeps its last 64-bit result here |
| 0x012A7418 | 20 | GameLODManager::init (0x0007EEB0): the CPU names XX, P3, P4, K7, NULL of GameLOD.cpp |
| 0x012F0878 | 4 | TheEmotionSystem, registered by GameEngine::init under that name |
