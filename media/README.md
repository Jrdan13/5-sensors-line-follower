# Media assets


\documentclass[aspectratio=169,10pt]{beamer}

% ============================================================
% PACKAGES
% ============================================================
\usepackage[utf8]{inputenc}
\usepackage[T1]{fontenc}
\usepackage{lmodern}
\usepackage{graphicx}
\usepackage{amsmath,amssymb}
\usepackage{booktabs}
\usepackage{array}
\usepackage{tikz}
\usepackage{hyperref}

\usetikzlibrary{
    positioning,
    arrows.meta,
    shapes.geometric,
    calc
}

% ============================================================
% COLORS
% ============================================================
\definecolor{MainBlue}{HTML}{233B53}
\definecolor{Sage}{HTML}{6B9290}
\definecolor{Terra}{HTML}{C47D59}
\definecolor{Ivory}{HTML}{F7F5F0}
\definecolor{Pale}{HTML}{E8EEEB}
\definecolor{TextGray}{HTML}{59636D}
\definecolor{SoftBlue}{HTML}{E5EBF0}

% ============================================================
% BEAMER THEME
% ============================================================
\setbeamercolor{normal text}{fg=TextGray,bg=Ivory}
\setbeamercolor{structure}{fg=MainBlue}
\setbeamercolor{frametitle}{fg=MainBlue,bg=Ivory}
\setbeamercolor{title}{fg=MainBlue}
\setbeamercolor{subtitle}{fg=TextGray}
\setbeamercolor{block title}{fg=white,bg=MainBlue}
\setbeamercolor{block body}{fg=TextGray,bg=Pale}
\setbeamercolor{alerted text}{fg=Terra}
\setbeamercolor{itemize item}{fg=Sage}
\setbeamercolor{itemize subitem}{fg=Terra}
\setbeamercolor{enumerate item}{fg=white,bg=MainBlue}

\setbeamertemplate{navigation symbols}{}
\setbeamertemplate{itemize item}{\small\raise1.2pt\hbox{\color{Sage}$\blacktriangleright$}}
\setbeamertemplate{itemize subitem}{\tiny\raise1pt\hbox{\color{Terra}$\bullet$}}

\setbeamertemplate{frametitle}{
    \vspace{0.25cm}
    \begin{beamercolorbox}[wd=\paperwidth,ht=0.65cm,dp=0.2cm,leftskip=0.45cm]{frametitle}
        \insertframetitle
    \end{beamercolorbox}
    \vspace{-0.05cm}
    {\color{Sage}\rule{\paperwidth}{0.8pt}}
}

% ============================================================
% FOOTER
% ============================================================
\setbeamertemplate{footline}{
    \leavevmode
    \hbox{
        \begin{beamercolorbox}[wd=.34\paperwidth,ht=2.7ex,dp=1.2ex,leftskip=0.4cm]{author in head/foot}
            \color{TextGray}\scriptsize
        \end{beamercolorbox}
        \begin{beamercolorbox}[wd=.46\paperwidth,ht=2.7ex,dp=1.2ex,center]{title in head/foot}
            \color{TextGray}\scriptsize Five-Sensor Line Follower
        \end{beamercolorbox}
        \begin{beamercolorbox}[wd=.20\paperwidth,ht=2.7ex,dp=1.2ex,rightskip=0.4cm plus 1fil]{date in head/foot}
            \color{MainBlue}\scriptsize\insertframenumber/\inserttotalframenumber
        \end{beamercolorbox}
    }
}

% ============================================================
% GENERAL SETTINGS
% ============================================================
\setbeamersize{text margin left=0.55cm,text margin right=0.55cm}
\setlength{\parskip}{3pt}

\newcommand{\tagline}[1]{%
    {\color{Sage}\small\textbf{#1}}%
}

\newcommand{\photoBox}[2]{%
    \begin{minipage}[c][3.1cm][c]{#1}
        \centering
        \IfFileExists{#2}{
            \includegraphics[width=\linewidth,height=3.0cm,keepaspectratio]{#2}
        }{
            \begin{tikzpicture}
                \draw[rounded corners=5pt,fill=Pale,draw=Sage]
                (0,0) rectangle (4,2.1);
                \node[align=center,text=TextGray] at (2,1.05)
                {\small Image unavailable\\[-1pt]\tiny #2};
            \end{tikzpicture}
        }
    \end{minipage}
}

\newcommand{\smallheading}[1]{%
    {\color{MainBlue}\textbf{#1}}\par\vspace{2pt}
}

% ============================================================
% TITLE INFORMATION
% ============================================================
\title{Five-Sensor PID Line Follower}
\subtitle{Design, Implementation and Experimental Evaluation}

\author{
    Fiyinfoluwa Ajepe
    \and
    Jordan Tcheutchoua Fogang
}

\institute{
    VIBOT Master's Programme\\
    Université Bourgogne Europe, France
}

\date{\today}

% ============================================================
% DOCUMENT
% ============================================================
\begin{document}

% ============================================================
% SLIDE 1 — TITLE
% ============================================================
\begin{frame}[plain]
    \begin{tikzpicture}[remember picture,overlay]
        \fill[Ivory] (current page.south west) rectangle (current page.north east);
        \fill[MainBlue] (current page.north west)
            rectangle ([yshift=-0.20cm]current page.north east);
        \fill[Sage] (current page.south west)
            rectangle ([yshift=0.16cm]current page.south east);
    \end{tikzpicture}

    \vspace{0.25cm}

    \begin{columns}[T,onlytextwidth]
        \column{0.18\textwidth}
        \centering
        \IfFileExists{logo-ube-drapeau - Copie.png}{
            \includegraphics[width=2.0cm,height=1.4cm,keepaspectratio]
            {logo-ube-drapeau - Copie.png}
        }{}

        \column{0.64\textwidth}
        \centering
        {\color{MainBlue}\Large\bfseries Five-Sensor PID Line Follower}\\[0.2cm]
        {\color{Sage}\large Design, Implementation and Experimental Evaluation}\\[0.25cm]
        {\color{TextGray}\small VIBOT Master's Programme}

        \column{0.18\textwidth}
        \centering
        \IfFileExists{ube logo - Copie.png}{
            \includegraphics[width=2.0cm,height=1.4cm,keepaspectratio]
            {ube logo - Copie.png}
        }{}
    \end{columns}

    \vspace{0.65cm}

    \begin{center}
        {\color{MainBlue}\rule{0.75\textwidth}{1pt}}\\[0.35cm]

        {\large\textbf{Fiyinfoluwa Ajepe}}\\[0.1cm]
        {\large\textbf{Jordan Tcheutchoua Fogang}}\\[0.4cm]

        {\color{TextGray}Université Bourgogne Europe}\\
        {\color{TextGray}France}\\[0.35cm]

        {\color{Sage}\today}
    \end{center}
\end{frame}

% ============================================================
% SLIDE 2 — OUTLINE
% ============================================================
\begin{frame}{Presentation Outline}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \begin{enumerate}
            \item Introduction and architecture
            \item Hardware components
            \item Sensor configuration
            \item Calibration and position estimation
            \item PID control
            \item Adaptive control strategy
            \item Differential-drive control
        \end{enumerate}

        \column{0.48\textwidth}
        \begin{enumerate}
            \setcounter{enumi}{7}
            \item Intersection handling
            \item Software implementation
            \item Physical implementation
            \item Experimental demonstration
            \item Results and limitations
            \item Future improvements
            \item Conclusion
        \end{enumerate}
    \end{columns}

    \vspace{0.35cm}
    \begin{block}{Project objective}
        Design and implement an autonomous mobile robot capable of
        following a black line using five infrared sensors and an
        adaptive PID controller.
    \end{block}
\end{frame}

% ============================================================
% SLIDE 3 — INTRODUCTION AND ARCHITECTURE
% ============================================================
\begin{frame}{Introduction and System Architecture}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \smallheading{Objective}
        \begin{itemize}
            \item Detect a black line on a white surface.
            \item Estimate the robot's lateral deviation.
            \item Adjust motor speeds continuously.
            \item Maintain stable tracking on straight and curved paths.
            \item Handle intersections and recover from deviations.
        \end{itemize}

        \smallheading{Control principle}
        The robot uses sensor measurements as feedback.
        The PID controller converts the tracking error into a
        correction command for the two motors.

        \column{0.48\textwidth}
        \centering
        \begin{tikzpicture}[
            node distance=0.45cm,
            block/.style={
                draw=MainBlue,
                fill=SoftBlue,
                rounded corners=4pt,
                minimum width=3.5cm,
                minimum height=0.65cm,
                align=center,
                font=\small
            },
            arrow/.style={-{Stealth[length=2mm]},thick,Sage}
        ]
            \node[block] (sensors) {Infrared sensors};
            \node[block,below=of sensors] (estimate) {Position estimation};
            \node[block,below=of estimate] (pid) {Adaptive PID controller};
            \node[block,below=of pid] (motors) {Motor driver and DC motors};

            \draw[arrow] (sensors) -- (estimate);
            \draw[arrow] (estimate) -- (pid);
            \draw[arrow] (pid) -- (motors);

            \draw[arrow] (motors.east) -- ++(0.55,0)
                |- ([xshift=0.2cm]sensors.east)
                node[pos=0.25,right,font=\tiny,text=TextGray]
                {Physical feedback};
        \end{tikzpicture}
    \end{columns}

    \vspace{0.2cm}
    \tagline{Closed-loop architecture: sensing, estimation, control and actuation.}
\end{frame}

% ============================================================
% SLIDE 4 — HARDWARE
% ============================================================
\begin{frame}{Hardware Components}

    \begin{columns}[T,onlytextwidth]
        \column{0.24\textwidth}
        \centering
        \photoBox{2.6cm}{uno.jpg}
        \smallheading{Arduino Uno}
        \scriptsize
        Main processing unit. Reads the sensors and computes
        the motor commands.

        \column{0.24\textwidth}
        \centering
        \photoBox{2.6cm}{ir.jpg}
        \smallheading{IR sensors}
        \scriptsize
        Five infrared sensors detect the contrast between
        the black line and white surface.

        \column{0.24\textwidth}
        \centering
        \photoBox{2.6cm}{l298n.jpg}
        \smallheading{L298N driver}
        \scriptsize
        Controls motor direction and speed using PWM signals.

        \column{0.24\textwidth}
        \centering
        \photoBox{2.6cm}{motor.jpg}
        \smallheading{DC motors}
        \scriptsize
        Two independently controlled motors provide
        differential steering.
    \end{columns}

    \vspace{0.3cm}
    \begin{block}{Main electronic components}
        Arduino Uno + 5 analog IR sensors + L298N motor driver
        + two DC motors + mobile robot chassis + power supply.
    \end{block}
\end{frame}

% ============================================================
% SLIDE 5 — SENSOR CONFIGURATION AND DETECTION
% ============================================================
\begin{frame}{Five-Sensor Configuration and Line Detection}

    \begin{columns}[T,onlytextwidth]
        \column{0.52\textwidth}
        \smallheading{Sensor arrangement}

        \centering
        \begin{tikzpicture}[
            sensor/.style={
                circle,
                draw=MainBlue,
                fill=Pale,
                minimum size=0.65cm,
                font=\scriptsize\bfseries
            }
        ]
            \node[sensor] (s1) at (0,0) {S1};
            \node[sensor] (s2) at (1.1,0) {S2};
            \node[sensor] (s3) at (2.2,0) {S3};
            \node[sensor] (s4) at (3.3,0) {S4};
            \node[sensor] (s5) at (4.4,0) {S5};

            \draw[Terra,very thick] (2.2,-0.65) -- (2.2,-1.2);
            \node[below=0.9cm of s3,font=\scriptsize,text=TextGray]
                {Black line};
        \end{tikzpicture}

        \vspace{0.2cm}
        \scriptsize
        \begin{tabular}{lll}
            \toprule
            Sensor & Position & Arduino pin\\
            \midrule
            S1 & Far left & A4\\
            S2 & Left & A3\\
            S3 & Center & A2\\
            S4 & Right & A1\\
            S5 & Far right & A0\\
            \bottomrule
        \end{tabular}

        \column{0.44\textwidth}
        \smallheading{Detection principle}

        \begin{itemize}
            \item Black line on a white background.
            \item Each sensor produces an analog reading.
            \item A threshold converts the reading into a binary state.
            \item Binary value 1 represents black.
            \item Binary value 0 represents white.
        \end{itemize}

        \begin{block}{Binary sensor pattern}
            Example: \texttt{00100}\\
            The center sensor detects the line.
        \end{block}
    \end{columns}
\end{frame}

% ============================================================
% SLIDE 6 — CALIBRATION AND POSITION ESTIMATION
% ============================================================
\begin{frame}{Calibration and Position Estimation}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \smallheading{Sensor calibration}

        Hysteresis is used to reduce unstable switching
        around the detection threshold.

        \[
        \begin{cases}
        S_i=1 & \text{if reading}\geq570\\
        S_i=0 & \text{if reading}\leq500
        \end{cases}
        \]

        Between 500 and 570, the previous sensor state
        is maintained.

        \vspace{0.15cm}
        \begin{block}{Important}
            These thresholds are intended for the analog
            sensor configuration. Digital-output modules
            require digital reading logic.
        \end{block}

        \column{0.48\textwidth}
        \smallheading{Weighted position estimation}

        Each sensor is assigned a position:

        \[
        p=[-24,-12,0,12,24]\text{ mm}
        \]

        The estimated line position is:

        \[
        e=
        \frac{\sum_{i=1}^{5}S_i p_i}
        {\sum_{i=1}^{5}S_i}
        \]

        \begin{itemize}
            \item Negative error: line is on the left.
            \item Zero error: line is centered.
            \item Positive error: line is on the right.
        \end{itemize}
    \end{columns}

    \vspace{0.15cm}
    \tagline{The estimated position is the feedback signal used by the controller.}
\end{frame}

% ============================================================
% SLIDE 7 — PID CONTROL
% ============================================================
\begin{frame}{PID Control}

    \smallheading{Proportional--Integral--Derivative controller}

    The controller computes a correction command from the tracking error:

    \[
    u(t)=K_p e(t)+K_i\int_0^t e(\tau)d\tau+
    K_d\frac{de(t)}{dt}
    \]

    \begin{columns}[T,onlytextwidth]
        \column{0.32\textwidth}
        \begin{block}{Proportional}
            \[
            P=K_p e
            \]
            Responds to the current deviation.
        \end{block}

        \column{0.32\textwidth}
        \begin{block}{Integral}
            \[
            I=K_i\int e\,dt
            \]
            Compensates persistent errors.
        \end{block}

        \column{0.32\textwidth}
        \begin{block}{Derivative}
            \[
            D=K_d\frac{de}{dt}
            \]
            Anticipates changes in the error.
        \end{block}
    \end{columns}

    \vspace{0.25cm}
    \begin{alertblock}{Design choice}
        The integral gain is set to zero in the current implementation.
        This avoids unnecessary integral accumulation and simplifies
        the controller response.
    \end{alertblock}
\end{frame}

% ============================================================
% SLIDE 8 — ADAPTIVE PID AND DERIVATIVE FILTER
% ============================================================
\begin{frame}{Adaptive PID and Derivative Filtering}

    \smallheading{Speed and gain adaptation}

    The controller changes its parameters according to the estimated
    tracking situation.

    \vspace{0.1cm}
    \centering
    \scriptsize
    \begin{tabular}{lcccc}
        \toprule
        Operating mode & Base speed & $K_p$ & $K_d$ & $K_i$\\
        \midrule
        Straight & 90 & 4.5 & 1.4 & 0\\
        Curve & 50 & 8.0 & 1.8 & 0\\
        Sharp turn & 25 & 7.0 & 2.2 & 0\\
        \bottomrule
    \end{tabular}

    \vspace{0.2cm}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \smallheading{Adaptive behavior}
        \begin{itemize}
            \item Higher speed on straight sections.
            \item Reduced speed in curves.
            \item Lower speed for sharp turns.
            \item Maximum PWM command: 150.
        \end{itemize}

        \column{0.48\textwidth}
        \smallheading{Derivative filtering}

        The raw derivative can be sensitive to sensor noise.

        \[
        D_f(k)=0.75D_f(k-1)+0.25D(k)
        \]

        This low-pass filter smooths the derivative contribution
        and reduces abrupt motor corrections.
    \end{columns}
\end{frame}

% ============================================================
% SLIDE 9 — DIFFERENTIAL DRIVE
% ============================================================
\begin{frame}{Differential-Drive Control}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \smallheading{Motor command generation}

        The PID output is translated into left and right motor speeds:

        \[
        V_L=V_{\text{base}}+u
        \]

        \[
        V_R=V_{\text{base}}-u
        \]

        \begin{itemize}
            \item Equal speeds: straight motion.
            \item Different speeds: curved motion.
            \item Large speed difference: sharp steering.
        \end{itemize}

        \column{0.48\textwidth}
        \centering
        \begin{tikzpicture}[scale=0.9]
            \draw[rounded corners=7pt,fill=Pale,draw=MainBlue,thick]
                (-1.3,-1.2) rectangle (1.3,1.2);

            \draw[fill=MainBlue] (-1.55,-0.8) rectangle (-1.3,0.8);
            \draw[fill=MainBlue] (1.3,-0.8) rectangle (1.55,0.8);

            \node[font=\small\bfseries,text=MainBlue] at (0,0.35)
                {Robot};
            \node[font=\scriptsize,text=TextGray] at (0,-0.1)
                {Chassis};

            \draw[-{Stealth},very thick,Sage]
                (-0.8,1.5) -- (-0.8,2.1);
            \draw[-{Stealth},very thick,Sage]
                (0.8,1.5) -- (0.8,2.1);

            \node[font=\scriptsize,text=TextGray] at (-1.85,0)
                {Left};
            \node[font=\scriptsize,text=TextGray] at (1.85,0)
                {Right};
        \end{tikzpicture}

        \vspace{0.1cm}
        \tagline{Independent wheel-speed control produces steering.}
    \end{columns}

    \begin{block}{Motor driver connections}
        ENA = 5, IN1 = 7, IN2 = 8\\
        ENB = 6, IN3 = 9, IN4 = 10
    \end{block}
\end{frame}

% ============================================================
% SLIDE 10 — INTERSECTIONS AND BRANCH SELECTION
% ============================================================
\begin{frame}{Intersection and Branch Selection}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \smallheading{Intersection detection}

        At a junction, several sensors can detect the black line
        simultaneously.

        \begin{center}
        \begin{tikzpicture}
            \foreach \x in {0,0.55,1.1,1.65,2.2}{
                \draw[fill=Pale,draw=MainBlue] (\x,0) circle (0.18);
            }
            \draw[Terra,line width=5pt] (0.15,0) -- (2.4,0);
            \draw[Terra,line width=5pt] (1.27,0) -- (1.27,1.0);
            \node[font=\scriptsize,text=TextGray] at (1.27,-0.55)
                {Multiple active sensors};
        \end{tikzpicture}
        \end{center}

        \begin{itemize}
            \item Multiple active sensors indicate a wider line region.
            \item The controller identifies possible branches.
            \item The selected branch determines the target position.
        \end{itemize}

        \column{0.48\textwidth}
        \smallheading{Branch selection strategy}

        \begin{block}{Left-priority}
            Selects the leftmost active sensor group.
        \end{block}

        \begin{block}{Right-priority}
            Selects the rightmost active sensor group.
        \end{block}

        \vspace{0.1cm}
        \small
        This is a local sensor-based decision strategy.
        It does not perform global path planning or map-based navigation.
    \end{columns}
\end{frame}

% ============================================================
% SLIDE 11 — SOFTWARE IMPLEMENTATION
% ============================================================
\begin{frame}{Software Implementation}

    \smallheading{Main control loop}

    \begin{center}
    \begin{tikzpicture}[
        node distance=0.35cm,
        process/.style={
            draw=MainBlue,
            fill=SoftBlue,
            rounded corners=3pt,
            minimum width=5.1cm,
            minimum height=0.48cm,
            align=center,
            font=\scriptsize
        },
        arrow/.style={-{Stealth[length=1.8mm]},thick,Sage}
    ]
        \node[process] (read) {Read the five analog sensors};
        \node[process,below=of read] (detect) {Apply thresholds and hysteresis};
        \node[process,below=of detect] (position) {Estimate line position and error};
        \node[process,below=of position] (mode) {Select operating mode and PID gains};
        \node[process,below=of mode] (control) {Compute filtered PID correction};
        \node[process,below=of control] (motor) {Generate left and right motor commands};

        \draw[arrow] (read) -- (detect);
        \draw[arrow] (detect) -- (position);
        \draw[arrow] (position) -- (mode);
        \draw[arrow] (mode) -- (control);
        \draw[arrow] (control) -- (motor);

        \draw[arrow] (motor.east) -- ++(0.6,0)
            |- ([xshift=0.6cm]read.east);
    \end{tikzpicture}
    \end{center}

    \vspace{0.15cm}
    \begin{block}{Implementation structure}
        The Arduino program separates sensor acquisition, line-position
        estimation, control computation, branch handling and motor actuation.
        This makes the control logic easier to maintain and tune.
    \end{block}
\end{frame}

% ============================================================
% SLIDE 12 — PHYSICAL IMPLEMENTATION
% ============================================================
\begin{frame}{Physical Implementation}

    \begin{columns}[T,onlytextwidth]
        \column{0.52\textwidth}
        \centering
        \photoBox{6.2cm}{robot.jpeg}
        \vspace{0.1cm}
        \smallheading{Mobile robot platform}
        \scriptsize
        The chassis integrates the Arduino board, motor driver,
        battery supply and two DC motors.

        \column{0.44\textwidth}
        \centering
        \photoBox{5.0cm}{sensors.jpeg}
        \vspace{0.1cm}
        \smallheading{Sensor positioning}
        \scriptsize
        The five infrared sensors are mounted at the front
        of the robot to detect the line before the wheels
        reach the corresponding section.
    \end{columns}

    \vspace{0.15cm}
    \tagline{The physical arrangement is essential for reliable line detection.}
\end{frame}

% ============================================================
% SLIDE 13 — EXPERIMENTAL DEMONSTRATION
% ============================================================
\begin{frame}{Experimental Demonstration}

    \begin{columns}[T,onlytextwidth]
        \column{0.53\textwidth}
        \centering

        \IfFileExists{robot.jpeg}{
            \href{run:demo.mp4}{
                \includegraphics[width=\linewidth,height=4.0cm,keepaspectratio]
                {robot.jpeg}
            }
        }{
            \begin{tikzpicture}
                \draw[rounded corners=5pt,fill=Pale,draw=Sage]
                    (0,0) rectangle (6,3.2);
                \node[align=center,text=TextGray] at (3,1.6)
                    {Demonstration video\\
                    \small demo.mp4};
            \end{tikzpicture}
        }

        \vspace{0.15cm}
        {\color{Sage}\small\textbf{Click on the image to open the video.}}

        \column{0.43\textwidth}
        \smallheading{Experimental objectives}

        \begin{itemize}
            \item Verify line detection.
            \item Observe straight-line tracking.
            \item Evaluate curve handling.
            \item Observe intersection behavior.
            \item Assess recovery after deviations.
            \item Check overall motion stability.
        \end{itemize}

        \begin{block}{Demonstration}
            The video illustrates the physical behavior
            of the implemented line-following robot.
        \end{block}
    \end{columns}

    \vspace{0.1cm}
    \scriptsize
    Note: support for external video links depends on the PDF viewer.
\end{frame}

% ============================================================
% SLIDE 14 — RESULTS, LIMITATIONS AND FUTURE WORK
% ============================================================
\begin{frame}{Results, Limitations and Future Work}

    \begin{columns}[T,onlytextwidth]
        \column{0.48\textwidth}
        \smallheading{Evaluation criteria}

        The implementation is evaluated using:

        \begin{itemize}
            \item Line-tracking accuracy.
            \item Smoothness of motion.
            \item Curve handling.
            \item Intersection handling.
            \item Recovery after line deviations.
            \item Stability of the control response.
        \end{itemize}

        \vspace{0.1cm}
        \begin{alertblock}{Current limitation}
            Quantitative performance metrics have not yet
            been established in this presentation.
            No numerical accuracy claim is made.
        \end{alertblock}

        \column{0.48\textwidth}
        \smallheading{Limitations}

        \begin{itemize}
            \item Sensitivity to lighting and surface conditions.
            \item Thresholds may require recalibration.
            \item Junction decisions are based on local sensor information.
            \item No encoder-based speed feedback.
        \end{itemize}

        \smallheading{Future improvements}

        \begin{itemize}
            \item Automatic sensor calibration.
            \item Systematic PID parameter optimization.
            \item Improved junction-state logic.
            \item Encoder-based motor speed control.
            \item More extensive quantitative testing.
        \end{itemize}
    \end{columns}
\end{frame}

% ============================================================
% SLIDE 15 — CONCLUSION AND REPOSITORY
% ============================================================
\begin{frame}{Conclusion and Questions}

    \begin{center}
        {\color{MainBlue}\LARGE\bfseries Conclusion}\\[0.25cm]

        \begin{minipage}{0.85\textwidth}
            \centering
            This project presents the design and implementation
            of a five-sensor line-following robot using an adaptive
            PID control strategy.
        \end{minipage}

        \vspace{0.2cm}

        \begin{tikzpicture}[
            node distance=0.1cm,
            item/.style={
                draw=Sage,
                fill=Pale,
                rounded corners=4pt,
                minimum width=7.5cm,
                minimum height=0.55cm,
                align=center,
                font=\small
            }
        ]
            \node[item] (a) {Five-sensor infrared detection};
            \node[item,below=of a] (b) {Weighted line-position estimation};
            \node[item,below=of b] (c) {Adaptive PID control};
            \node[item,below=of c] (d) {Differential-drive motor actuation};
            \node[item,below=of d] (e) {Physical robot implementation};
        \end{tikzpicture}

        \vspace{0.15cm}

        {\color{Sage}\large\bfseries Thank You!}\\[0.10cm]
        {\color{TextGray}Questions and Discussion}

        \vspace{0.10cm}

        \href{https://github.com/Jrdan13/5-sensors-line-follower}{
            \color{MainBlue}\underline{GitHub Repository}
        }
    \end{center}
\end{frame}

\end{document}
