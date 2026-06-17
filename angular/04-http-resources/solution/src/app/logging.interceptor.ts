import { HttpInterceptorFn } from '@angular/common/http';
import { tap } from 'rxjs/operators';

export const loggingInterceptor: HttpInterceptorFn = (req, next) => {
  console.log(`[HTTP] ${req.method} ${req.urlWithParams}`);
  return next(req).pipe(
    tap({
      next: () => console.log(`[HTTP] ${req.method} ${req.urlWithParams} — success`),
      error: (err) => console.error(`[HTTP] ${req.method} ${req.urlWithParams} — failed: ${err.message}`)
    })
  );
};
