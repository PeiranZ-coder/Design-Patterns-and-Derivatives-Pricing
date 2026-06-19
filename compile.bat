@echo off
echo Compiling OptionPricing...
g++ -std=c++14 -Wall -O2 -o OptionPricing main.cpp TrinomialTree.cpp RandomTree.cpp Random.cpp PayOffFactory.cpp ArgList.cpp ConcretePayOffs.cpp Observable.cpp Observer.cpp TreeObservable.cpp OptionPricingReportWriter.cpp ObservableTrees.cpp ReportGenerator.cpp SensitivityAnalyzer.cpp GreeksCalculator.cpp -I.

echo Compiling PartI...
g++ -std=c++14 -Wall -O2 -o PartI PartIMain.cpp TrinomialTree.cpp RandomTree.cpp Random.cpp -I.

echo Compiling PartII...
g++ -std=c++14 -Wall -O2 -o PartII PartIIMain.cpp ArgList.cpp PayOffFactory.cpp ConcretePayOffs.cpp TrinomialTree.cpp RandomTree.cpp Random.cpp -I.

echo All compilations completed!