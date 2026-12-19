import { HttpInterceptorFn } from '@angular/common/http';
import { inject } from '@angular/core';
import { BROWSER_STORAGE } from '../storage';

export const jwtInterceptor: HttpInterceptorFn = (request, next) => {
  const storage = inject(BROWSER_STORAGE);
  const token = storage.getItem('travlr-token');
  const isAuthApi = request.url.endsWith('/login') || request.url.endsWith('/register');

  if (token && !isAuthApi) {
    const authReq = request.clone({
      setHeaders: { Authorization: `Bearer ${token}` }
    });
    return next(authReq);
  }

  return next(request);
};