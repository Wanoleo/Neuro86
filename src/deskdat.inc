graphical db 0
guided db 0
savedMode db 3
mouseOK db 0
held db 0
choiceGate dw 0
choiceLimit dw 100
bits dw 0
action db 0
notice dw 0
scriptPos dw 0
shotNumber db 0
shotName db 'UI00.RAW',0
gx dw 0
gy dw 0
navKeys db 'gtipdhf'
keySequence dw 'f','l',13,27,'g','2','-',13,'1','2',27,'t',27,'i',27,'p','v',27,'f','s',13,'l',13,27,'d','r',13,4d00h,' ',13,'c','w','9',27,'h',27,27,'n',27,13
keyEnd label word

dashboardTitle db 'NEURO86   /   Learning laboratory',0
navG db 'G',0
linkG db 'Gate trainer',0
navT db 'T',0
linkT db 'Learning curves',0
navI db 'I',0
linkI db 'Update inspector',0
navP db 'P',0
linkP db 'Decision boundary',0
navD db 'D',0
linkD db 'Digit studio',0
navH db 'H',0
linkH db 'Confusion matrix',0
navF db 'F',0
linkF db 'Model storage',0
dashExit db 'Esc  Exit',0
gate_pageTitle db 'Gate laboratory',0
chooseLab db 'Gate',0
capLab db 'Epoch limit',0
gateKeys db 'Left/right gate   -/+ limit',0
startHelp db 'Enter Train S Step R Reset V Table',0
activeLab db 'Active model',0
paramLab db 'W1      W2      Bias     Epoch',0
inputLab db 'X1    X2    Prediction   Accuracy %',0
noGateText db 'Train or load a gate model first.',0
files_pageTitle db 'Model storage   /   Gate parameters',0
modelPath db 'Working file   MODEL.DAT',0
backupPath db 'Backup         MODEL.BAK',0
fileOps db 'S  Save model      L  Load model',0
confirm_pageTitle db 'Confirm action',0
confirmHint db 'Enter  Confirm       N  Cancel',0
progress_panelTitle db 'Training',0
epochLab db 'Current epoch',0
eraseCnt db '    ',0
heat_pageTitle db 'Digit evaluation   /   Held-out split',0
matrixAxes db 'Actual rows / predicted columns',0
evalLab db 'Accuracy %       Epochs',0
needDigits db 'Open Digit studio and press R to train.',0
savedText db 'Model saved.',0
restoredText db 'Model loaded.',0
fileError db 'File error. Check MODEL.DAT and disk.',0
failedText db 'Training failed. Check the dataset.',0
retrainText db 'R Train  W Weights',0
askSave db 'Save current gate to MODEL.DAT?',0
askLoad db 'Replace active gate from MODEL.DAT?',0
askExit db 'Exit Neuro86 and return to DOS?',0
gn0 db 'AND',0
gn1 db 'OR',0
gn2 db 'NAND',0
gn3 db 'NOR',0
gn4 db 'XOR',0
gateNames dw gn0,gn1,gn2,gn3,gn4
confirmNames dw askSave,askLoad,askExit
heatColors db 8,1,3,2,5,9
bias2scale equ 11

fontSeg dw 0
fontOfs dw 0
progressFile db 'PROGRESS.RAW',0
gainText db 'Online mistakes',0
rateText db 'Accuracy %',0
lineText db 'V Values  E Input  Cyan: boundary',0
progressKind db 0
progressCaptured db 0

neuronView dw 0
weightTitle db 'Digit parameters',0
weightLegend db '0-9  Choose neuron',0
weightNeuron db 'Neuron',0
weightBias db 'Bias',0
tableTitle db '2D classification   /   Held-out data',0
tableColumns db 'X     Y     Label    Score    Class',0
tableBack db 'P  Plot',0

focusCard dw 0
themeTitle db 'NEURO86',0
themeSubtitle db 'NEURAL COMPUTING LAB',0
themeReady db 'READY',0
themeFooter db 'Arrows Move Enter Open',0
themeFooter2 db 'H Heatmap ? Help Esc Exit',0
themeKeys db 'g','p','d','t','i','f'
themeHeads dw th0,th1,th2,th3,th4,th5
themeSubs dw ts0,ts1,ts2,ts3,ts4,ts5
th0 db 'Gate trainer',0
th1 db '2D classifier',0
th2 db 'Digit studio',0
th3 db 'Learning curves',0
th4 db 'CPU inspector',0
th5 db 'Model storage',0
ts0 db 'Perceptrons',0
ts1 db 'Boundaries',0
ts2 db 'Draw / predict',0
ts3 db 'Analytics',0
ts4 db 'Calculations',0
ts5 db 'Save / restore',0
themeCard dw 0
themeX dw 0
themeY dw 0
themePalette db 2,5,8, 4,9,13, 14,48,29, 6,14,18
 db 48,16,19, 29,20,40, 43,32,15, 36,41,45
 db 10,16,20, 6,15,19, 15,51,32, 8,49,54
 db 55,23,23, 40,28,49, 59,46,22, 55,58,60

themeKeyText db 'G',0

stepMode db 0
coordPair db 0,0,0
coordField dw 0
coordValue dw 0
coordCount dw 0
coordMinus db 0
coordError db 0
coordScore dw 0
coordGuess dw 0
truthTitle db 'Gate truth table',0
truthHead db 'X1    X2    Target    Prediction',0
xorNote db 'XOR is not linearly separable.',0
stepHelp db 'S one epoch  R reset  1/2 inputs',0
helpTitle db 'Neuro86 help',0
helpLines dw hl0,hl1,hl2,hl3,hl4,hl5,hl6,hl7
hl0 db 'Arrows / Enter: dashboard selection',0
hl1 db 'G Gates   P 2D   D Digits   T Curves',0
hl2 db 'I Inspector   F Files   H Heatmap',0
hl3 db 'Gate: Enter train S step R reset',0
hl4 db '2D: E input signed -8..8; Tab field',0
hl5 db 'Digit: R train Space draw Enter infer',0
hl6 db 'Mouse: click cards, cells and buttons',0
hl7 db 'Synthetic patterns; not handwriting.',0
coordTitle db '2D interactive prediction',0
coordHelp db 'Tab X/Y  - sign  0..8  Backspace',0
coordCommit db 'Enter apply   Esc back',0
coordX db 'X',0
coordY db 'Y',0
coordResult db 'Score         Prediction',0
coordInvalid db 'Enter an integer from -8 to 8.',0
coordEdit db 'Editing',0

extendedRun db 0
extraSequence dw 4d00h,13,'e','-', '8',13,9,'8',13,'9',13,8,27,'g','r','s','s','s','s','s','s','v',27,'?',27,27,13
extraEnd label word

pausedText db 'Paused - S continues training',0
pointPanel db 'W1',0
pointPanel2 db 'W2',0
pointPanelBias db 'Bias',0
sampleLabel db 'Samples',0
syntheticLabel db 'Synthetic held-out patterns',0
heatSamples dw 0
trainLegend0 db 'Train 0',0
trainLegend1 db '1',0
plotTitleNew db '2D training and held-out points',0
gateMistakes db 'Last epoch mistakes',0
gateMistUnknown db 'Last epoch mistakes unavailable',0
storageModel db 'Active:',0
storageEmpty db 'Active: no gate model',0
storageEpoch db 'Epoch',0
