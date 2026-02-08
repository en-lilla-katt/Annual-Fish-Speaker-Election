add_library(common
        Threadable.cpp Threadable.h
        simulation/Cooldown.cpp simulation/Cooldown.h
        simulation/FPSCounter.cpp simulation/FPSCounter.h
        simulation/Updatable.cpp simulation/Updatable.h
        simulation/Simulator.cpp simulation/Simulator.h
        simulation/CustomUpdater.cpp simulation/CustomUpdater.h
        simulation/CustomSourceUpdater.cpp simulation/CustomSourceUpdater.h
        simulation/SelfDestructAfterUpdate.cpp simulation/SelfDestructAfterUpdate.h
)
