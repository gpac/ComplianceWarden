
#include "core/spec.h"
#include "utils/isobmff_derivations.h"

#include <cstring>

std::vector<const Box *> findBoxes(const Box &root, uint32_t fourcc);

static bool isUncompressed(Box const &root)
{
  if(!findBoxes(root, FOURCC("uncC")).empty())
    return true;

  if(!findBoxes(root, FOURCC("uncv")).empty())
    return true;

  for(Box const *infe : findBoxes(root, FOURCC("infe")))
    for(Symbol const &sym : infe->syms)
      if(sym.name && std::strcmp(sym.name, "item_type") == 0 && static_cast<uint32_t>(sym.value) == FOURCC("unci"))
        return true;

  return false;
}

static const SpecDesc specUncompressed = {
  "uncompressed",
  "ISO/IEC 23001-17:2024 - The Uncompressed Codec",
  { "isobmff" },
  { { "The cmpd shall precede the uncC\n"
      "When both UncompressedFrameConfigBox and ComponentDefinitionBox are present in the sample entry, the "
      "ComponentDefinitionBox shall precede the UncompressedFrameConfigBox",
      [](Box const &root, IReport *out) {
        (void)root;
        (void)out;
        // TODO
      } }

  },
  isUncompressed,
};

static auto const registered = registerSpec(&specUncompressed);