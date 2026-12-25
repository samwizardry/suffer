export module suffer.simulation.serverhost;

import std;

export import suffer.simulation.simulation;

export namespace suffer::simulation {

class ServerHost {
private:
    ISimulation* m_simulation;

public:
    explicit ServerHost(ISimulation& simulation);
    ~ServerHost();
    ServerHost(const ServerHost&) = delete;
    ServerHost& operator=(const ServerHost&) = delete;
    ServerHost(ServerHost&&) = delete;
    ServerHost& operator=(ServerHost&&) = delete;

    void run(std::uint64_t maxTicks = 5, double fixedDt = 0.25);
};

}
