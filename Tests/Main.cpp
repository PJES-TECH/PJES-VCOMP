#include <JuceHeader.h>
#include <iostream>

class VCOMPUnitTestRunner final : public juce::UnitTestRunner
{
public:
    void logMessage(const juce::String& message) override
    {
        std::cout << message << std::endl;
    }
};

int main()
{
    VCOMPUnitTestRunner runner;

    runner.setAssertOnFailure(false);
    runner.setPassesAreLogged(true);
    runner.runAllTests();

    bool failed = false;

    for (int i = 0; i < runner.getNumResults(); ++i)
    {
        const auto* result = runner.getResult(i);

        if (result != nullptr && result->failures > 0)
            failed = true;
    }

    std::cout << (failed
        ? "PJES VCOMP tests FAILED"
        : "All PJES VCOMP tests PASSED") << std::endl;

    return failed ? 1 : 0;
}
