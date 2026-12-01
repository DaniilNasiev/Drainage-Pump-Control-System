[English](testing.md) | [Русский](testing_RU.md)

# Testing and results

| Evidence | Reported observation | Thesis location |
| --- | --- | --- |
| Schedule entry | Keypad entries were displayed, followed by temperatures and the last start once the controller entered the waiting state. | §5.1, figures 5.6–5.8 |
| Warm scheduled cycle | At a matching time and valid start conditions the pump ran until the lower float closed. The LCD showed temperatures and start time. | §5.1, figure 5.9 |
| Cold start | In the reported below-zero water test the pump stayed off and the displayed schedule moved from 14:05 to 15:05. | §5.1, figure 5.10a |
| Emergency response | The keypad selected float-only control. The LCD showed temperatures, last start and emergency mode. | §5.1, figure 5.10b |
| Phone link | The thesis shows the Android interface receiving operating data beside the controller. | §5.2, figure 5.17, [bench photograph](../mobile-app/screenshots/bluetooth-bench.jpg) |

These are observations reported for the thesis prototype. The archive contains no raw time series, calibrated flow measurements or trial counts from which to calculate accuracy or reliability. The selected sketch has [branch and date-handling limitations](control.md) relevant to repeating the cold test.

## MATLAB/Simulink study

Chapter 2 models water entering a collection well through a valve and being removed by a pump. In the example trace (figure 2.9), pumping starts when the modeled water level reaches 3.5 m and continues to the 1.0 m lower threshold. The valve belongs to the simulated plant. The prototype controller uses physical float switches at two heights. The archive contains model illustrations and discussion, with no editable Simulink model or logged simulation output identified.
