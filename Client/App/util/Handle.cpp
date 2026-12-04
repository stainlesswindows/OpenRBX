#include "util/Handle.h"

#include "v8tree/Instance.h"

namespace RBX {

InstanceHandle::InstanceHandle() : target(std::make_shared<std::shared_ptr<Instance>>())
{
}

bool InstanceHandle::empty() const
{
	return !target || target->get() == nullptr;
}

void InstanceHandle::linkTo(std::shared_ptr<Instance> target)
{
	if (!this->target) {
		this->target = std::make_shared<std::shared_ptr<Instance>>(target);
	}
	else {
		*this->target = target;
	}
}

bool InstanceHandle::operatorLess(const InstanceHandle& other) const
{
	return getTarget() < other.getTarget();
}

InstanceHandle::InstanceHandle(Instance* target)
	: target(std::make_shared<std::shared_ptr<Instance>>(shared_from(target)))
{
}

} // namespace RBX
