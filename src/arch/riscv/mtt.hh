#ifndef __ARCH_RISCV_MTT_HH__
#define __ARCH_RISCV_MTT_HH__

#include <string>
#include <vector>

#include "base/types.hh"
#include "mem/port.hh"
#include "mem/packet.hh"
#include "mem/request.hh"
#include "sim/sim_object.hh"
#include "sim/system.hh"
#include "cpu/thread_context.hh"
#include "arch/generic/mmu.hh"
#include "arch/riscv/faults.hh"
#include "arch/riscv/isa.hh"
#include "params/MTT.hh"

namespace gem5
{

namespace RiscvISA
{

class MTT : public SimObject
{
  public:
    class MTTPort : public RequestPort
    {
      public:
        MTTPort(const std::string &_name, MTT *_mtt)
            : RequestPort(_name, _mtt), mtt(_mtt)
        {}

        bool recvTimingResp(PacketPtr pkt) override { return true; }
        void recvReqRetry() override {}

      private:
        MTT *mtt;
    };

    typedef MTTParams Params;

    MTT(const Params &p);

    Port &getPort(const std::string &if_name, PortID idx = InvalidPortID) override;

    Fault walkMTT(const RequestPtr &req, BaseMMU::Mode mode, PrivilegeMode pmode, ThreadContext *tc, Addr vaddr = 0, Tick *latency = nullptr);

  private:
    MTTPort mttPort;
    System *system;
    RequestorID masterId;
};

} // namespace RiscvISA
} // namespace gem5

#endif // __ARCH_RISCV_MTT_HH__
